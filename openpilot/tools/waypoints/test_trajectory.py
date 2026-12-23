"""
Offline checks for trajectory.py: path math, odometry, and a closed-loop simulation with
aged plans and actuator delay (no car, no messaging).

  pytest openpilot/tools/waypoints/test_trajectory.py
"""
from __future__ import annotations

import math
from collections import deque
from dataclasses import dataclass, field

import numpy as np

from openpilot.tools.waypoints.trajectory import (
  EgoOdometry, TrackingController, arc_step, trajectory_from_plan, wrap_angle,
)

DT = 0.05
DT_CTRL = 0.01
T_WP = (np.arange(8) + 1.0) * 0.5


# ---------------------------------------------------------------- reference route
class Route:
  """Reference path by curvature over arc length, and a speed profile over time."""

  def __init__(self, curvature_fn, speed_fn, t_max: float):
    self.t = np.arange(0.0, t_max + 10.0, 0.01)
    v = np.array([speed_fn(t) for t in self.t])
    s = np.concatenate([[0.0], np.cumsum(0.5 * (v[1:] + v[:-1]) * 0.01)])
    x = np.zeros_like(s)
    y = np.zeros_like(s)
    psi = np.zeros_like(s)
    for i in range(1, len(s)):
      ds = s[i] - s[i - 1]
      k = curvature_fn(0.5 * (s[i] + s[i - 1]))
      x[i], y[i], psi[i] = arc_step(x[i - 1], y[i - 1], psi[i - 1], ds / 0.01, k, 0.01)
    self.x, self.y, self.psi, self.v, self.s = x, y, psi, v, s

  def at(self, t):
    return (np.interp(t, self.t, self.x), np.interp(t, self.t, self.y),
            np.interp(t, self.t, np.unwrap(self.psi)), np.interp(t, self.t, self.v))

  def cross_track(self, x: float, y: float) -> float:
    d2 = (self.x - x) ** 2 + (self.y - y) ** 2
    j = int(np.argmin(d2))
    return -math.sin(self.psi[j]) * (x - self.x[j]) + math.cos(self.psi[j]) * (y - self.y[j])


def clothoid_curvature(knots):
  """Piecewise-linear curvature over arc length (clothoid transitions, like real roads)."""
  s_k, k_k = zip(*knots, strict=True)
  return lambda s: float(np.interp(s, s_k, k_k))


def s_curve_route(v=10.0):
  # left R=40 then right R=50, 20 m clothoids; 2.5 m/s^2 at 36 km/h, inside controlsd's 3 m/s^2 clip
  curv = clothoid_curvature([(0, 0), (40, 0), (60, 1 / 40), (120, 1 / 40), (140, 0), (160, 0),
                             (180, -1 / 50), (240, -1 / 50), (260, 0)])
  return Route(curv, lambda t: v, 30.0)


def fast_s_curve_route(v=15.0):
  # left then right R=120 at 54 km/h (1.9 m/s^2), 30 m clothoids
  curv = clothoid_curvature([(0, 0), (40, 0), (70, 1 / 120), (160, 1 / 120), (220, -1 / 120), (310, -1 / 120), (340, 0)])
  return Route(curv, lambda t: v, 28.0)


def stop_go_route():
  def speed(t):
    if t < 4: return 10.0
    if t < 9: return 10.0 - 2.0 * (t - 4)   # brake 2 m/s^2 to 0
    if t < 12: return 0.0
    return min(1.5 * (t - 12), 10.0)
  return Route(clothoid_curvature([(0, 0), (30, 0), (50, 1 / 60)]), speed, 25.0)


# ---------------------------------------------------------------- car
@dataclass
class Car:
  lat_delay: float = 0.25         # true pure delay of the steering loop
  lat_tau: float = 0.08           # plus a first-order lag
  long_delay: float = 0.3
  long_tau: float = 0.2
  x: float = 0.0
  y: float = 0.0
  psi: float = 0.0
  v: float = 10.0
  a: float = 0.0
  curv: float = 0.0
  desired_curv: float = 0.0
  lat_q: deque = field(default_factory=deque)
  long_q: deque = field(default_factory=deque)

  def step(self, t: float, curv_cmd: float, accel_cmd: float) -> None:
    # controlsd's ISO lateral jerk / accel limit on the request
    v = max(self.v, 1.0)
    max_rate = 5.0 / v ** 2
    self.desired_curv = float(np.clip(curv_cmd, self.desired_curv - max_rate * DT_CTRL, self.desired_curv + max_rate * DT_CTRL))
    self.desired_curv = float(np.clip(self.desired_curv, -3.0 / v ** 2, 3.0 / v ** 2))
    self.lat_q.append((t + self.lat_delay, self.desired_curv))
    self.long_q.append((t + self.long_delay, accel_cmd))
    c_in = self.curv
    while self.lat_q and self.lat_q[0][0] <= t:
      c_in = self.lat_q.popleft()[1]
    a_in = self.a
    while self.long_q and self.long_q[0][0] <= t:
      a_in = self.long_q.popleft()[1]
    self.curv += (c_in - self.curv) * DT_CTRL / self.lat_tau
    self.a += (a_in - self.a) * DT_CTRL / self.long_tau
    if self.v <= 0.0 and self.a < 0.0:
      self.a = 0.0
    self.x, self.y, self.psi = arc_step(self.x, self.y, self.psi, self.v, self.curv, DT_CTRL)
    self.v = max(self.v + self.a * DT_CTRL, 0.0)


def make_plan(route: Route, car_pose, t_odom: float, plan_age: float, plan_from_pose=None):
  """
  Perfect plan, expressed in the car frame at t_odom.

  plan_from_pose None: fixed timetable, the route's schedule from plan_t.
  plan_from_pose (x, y): receding horizon, the schedule restarted from the route point nearest
  to where the car was at plan_t (what a replanning planner does: lag never builds up).
  """
  plan_t = t_odom - plan_age
  tau0 = plan_t
  if plan_from_pose is not None:
    d2 = (route.x - plan_from_pose[0]) ** 2 + (route.y - plan_from_pose[1]) ** 2
    tau0 = float(route.t[int(np.argmin(d2))])
  xr, yr, _, _ = route.at(tau0 + T_WP)
  cx, cy, cpsi = car_pose
  c, s = math.cos(cpsi), math.sin(cpsi)
  dx, dy = xr - cx, yr - cy
  return c * dx + s * dy, -s * dx + c * dy


class Planner:
  """Laptop side of the sim: emits a plan every cycle, aged plan_age, arriving transit later."""

  def __init__(self, route: Route, plan_age: float, transit: float, replan: bool):
    self.route, self.plan_age, self.transit, self.replan = route, plan_age, transit, replan
    self.hist: deque = deque()
    self.pending: deque = deque()

  def tick(self, t: float, car: Car):
    self.hist.append((t, car.x, car.y))
    while self.hist and self.hist[0][0] < t - self.plan_age - 0.1:
      self.hist.popleft()
    src = None
    if self.replan:
      _, hx, hy = min(self.hist, key=lambda h: abs(h[0] - (t - self.plan_age)))
      src = (hx, hy)
    px, py = make_plan(self.route, (car.x, car.y, car.psi), t, self.plan_age, src)
    self.pending.append((t + self.transit, t, px, py))

  def arrived(self, t: float):
    while self.pending and self.pending[0][0] <= t + 1e-9:
      yield self.pending.popleft()


def simulate(route: Route, t_end: float, plan_age=0.3, transit=0.03, told_lat_delay=0.33, told_long_delay=0.3,
             replan=True):
  """Closed loop at 100 Hz, device and planner at 20 Hz; rows (t, e_lat, e_along, v, v_route, curv_cmd, accel_cmd)."""
  x0, y0, psi0, vr0 = route.at(0.0)
  car = Car(x=x0, y=y0, psi=psi0, v=vr0)
  odom = EgoOdometry()
  ctrl = TrackingController(DT)
  planner = Planner(route, plan_age, transit, replan)
  traj = None
  curv_cmd, accel_cmd = 0.0, 0.0
  log = []
  for i in range(int(round(t_end / DT_CTRL))):
    t = i * DT_CTRL
    if i % 5 == 0:
      planner.tick(t, car)
      odom.update(t, car.v, car.curv)
      for _arr, t_odom, px, py in planner.arrived(t):
        traj = trajectory_from_plan(odom, px, py, T_WP, odom_stamp_mono=t_odom, age_at_stamp=plan_age, now=t)
      if traj is not None and t > plan_age:
        out = ctrl.update(traj, odom, t, car.v, car.a, car.curv, told_lat_delay, told_long_delay)
        curv_cmd, accel_cmd = out.curvature, float(np.clip(out.accel, -3.5, 2.0))
        if out.should_stop and car.v < 0.3:
          accel_cmd = min(accel_cmd, -0.5)
      xr, yr, _, vr = route.at(t)
      along = math.cos(car.psi) * (xr - car.x) + math.sin(car.psi) * (yr - car.y)
      log.append((t, route.cross_track(car.x, car.y), along, car.v, vr, curv_cmd, accel_cmd))
    car.step(t, curv_cmd, accel_cmd)
  return np.array(log)


# ---------------------------------------------------------------- tests
def test_spline_recovers_circle():
  # a 2.3 s old plan leaves ~6 points; here 6 points over 2.5 s of a tight R=30 m arc (48 degrees)
  R, v = 30.0, 10.0
  t = T_WP[:6]
  th = v * t / R
  odom = EgoOdometry()
  odom.update(0.0, 0.0, 0.0)
  traj = trajectory_from_plan(odom, R * np.sin(th), R * (1 - np.cos(th)), t, 0.0, 0.0, 0.0)
  ps = traj.sample(np.linspace(1.0, 2.5, 7))
  assert np.allclose(ps.curvature, 1 / R, rtol=0.03)
  assert np.allclose(ps.v, v, rtol=0.01)
  assert np.allclose(ps.a, 0.0, atol=0.05)


def test_fit_stays_on_clean_waypoints():
  R, v = 30.0, 10.0
  t = T_WP[:4]
  th = v * t / R
  odom = EgoOdometry()
  odom.update(0.0, 0.0, 0.0)
  traj = trajectory_from_plan(odom, R * np.sin(th), R * (1 - np.cos(th)), t, 0.0, 0.0, 0.0)
  ps = traj.sample(t)
  assert np.allclose(ps.x, R * np.sin(th), atol=0.02) and np.allclose(ps.y, R * (1 - np.cos(th)), atol=0.02)


def test_noisy_waypoints_are_averaged():
  rng = np.random.default_rng(0)
  odom = EgoOdometry()
  odom.update(0.0, 0.0, 0.0)
  accels = []
  for _ in range(50):
    traj = trajectory_from_plan(odom, 10.0 * T_WP + rng.normal(0, 0.05, 8), rng.normal(0, 0.05, 8), T_WP, 0.0, 0.0, 0.0)
    accels.append(float(traj.sample(np.array([1.0])).a[0]))
  assert np.std(accels) < 0.15, "5 cm of waypoint noise must not turn into more than ~0.15 m/s^2 of accel noise"


def test_stop_plan():
  odom = EgoOdometry()
  odom.update(0.0, 10.0, 0.0)
  traj = trajectory_from_plan(odom, np.zeros(8), np.zeros(8), T_WP, 0.0, 0.0, 0.0)
  assert traj.is_stop
  ctrl = TrackingController(DT)
  out = ctrl.update(traj, odom, 0.0, 10.0, 0.0, 0.0, 0.3, 0.3)
  assert out.accel < 0.0 and out.v_ref == 0.0


def test_odometry_pins_plan_to_ground():
  # a plan taken at t=0 must describe the same ground points after the car drove 1 s on an arc
  odom = EgoOdometry()
  for i in range(21):
    odom.update(i * 0.05, 10.0, 0.02)
  x0, y0, p0 = odom.pose_at(0.0)
  assert abs(x0) < 1e-9 and abs(y0) < 1e-9 and abs(p0) < 1e-9
  x1, y1, p1 = odom.pose_at(1.0)
  ex, ey, ep = arc_step(0.0, 0.0, 0.0, 10.0, 0.02, 1.0)
  assert abs(x1 - ex) < 1e-6 and abs(y1 - ey) < 1e-6 and abs(wrap_angle(p1 - ep)) < 1e-9


def _rms(a):
  return float(np.sqrt(np.mean(a ** 2)))


PLAN_AGES = (0.3, 2.3)   # the planner's latency now, and the older E2E planner's

# Cross-track limits. They were 0.1 m RMS / 0.25 m max (0.5 stop-and-go, 0.3 with noise) for
# LAT_FB_TIME = 1.0 s, which this file's fast toy car (0.25 s delay + 0.08 s lag) tracks tightly but
# which is unstable in the closed-loop simulator with openpilot's real torque controller
# (IRiS_AV_dataset planning/irisav_ctrlsim). With the 3.0 s that is stable there, this car reaches
# ~0.24 m RMS / 0.44 m max, 0.61 m in stop-and-go and 0.34-0.84 m with 15 cm waypoint noise (seeds 1-3).
# Tighten again once the feedback time is settled on the real car.
CTE_RMS_MAX = 0.3
CTE_MAX = 0.5
CTE_MAX_STOP_GO = 0.8
CTE_MAX_NOISY = 1.0


def test_closed_loop_s_curve():
  for age in PLAN_AGES:
    for replan in (True, False):
      log = simulate(s_curve_route(), 30.0, plan_age=age, replan=replan)
      steady = log[log[:, 0] > 4.0]
      assert _rms(steady[:, 1]) < CTE_RMS_MAX, f"cross-track RMS (age={age}, replan={replan})"
      assert np.max(np.abs(steady[:, 1])) < CTE_MAX, f"cross-track max (age={age}, replan={replan})"


def test_closed_loop_fast_s_curve():
  for age in PLAN_AGES:
    log = simulate(fast_s_curve_route(), 28.0, plan_age=age)
    steady = log[log[:, 0] > 4.0]
    assert _rms(steady[:, 1]) < CTE_RMS_MAX, f"cross-track RMS (age={age})"
    assert np.max(np.abs(steady[:, 1])) < CTE_MAX, f"cross-track max (age={age})"


def test_closed_loop_stop_and_go_keeps_schedule():
  for age in PLAN_AGES:
    log = simulate(stop_go_route(), 24.0, plan_age=age, replan=False)
    steady = log[log[:, 0] > 4.0]
    assert np.max(np.abs(steady[:, 1])) < CTE_MAX_STOP_GO, f"cross-track max (age={age})"
    assert np.max(np.abs(steady[:, 2])) < 1.5, f"along-track max (age={age})"
    assert np.max(np.abs(steady[:, 3] - steady[:, 4])) < 1.0, f"speed error max (age={age})"
    stopped = log[(log[:, 0] > 10.5) & (log[:, 0] < 11.5)]
    assert np.all(stopped[:, 3] < 0.3), f"car holds the stop (age={age})"


def test_closed_loop_noisy_waypoints():
  rng = np.random.default_rng(1)
  global make_plan
  clean = make_plan
  make_plan = lambda *a, **k: tuple(np.asarray(v) + rng.normal(0, 0.15, 8) for v in clean(*a, **k))  # noqa: E731
  try:
    log = simulate(fast_s_curve_route(), 28.0)
  finally:
    make_plan = clean
  steady = log[log[:, 0] > 4.0]
  assert np.max(np.abs(steady[:, 1])) < CTE_MAX_NOISY, "cross-track max with 15 cm waypoint noise"
  assert np.std(np.diff(steady[:, 6])) / DT < 1.0, "accel command jerk std with 15 cm waypoint noise"
