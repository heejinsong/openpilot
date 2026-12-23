"""
Delay-compensated tracking of timed waypoints, the way modeld's action output works.

modeld does not hand controlsd a path: it hands it the curvature and acceleration that are
needed *one actuator delay from now* (action_t = lateralDelay / longitudinalActuatorDelay +
smoothing + half a cycle). This module does the same for the external planner:

  1. EgoOdometry dead-reckons the car (vEgo, measured curvature) so a plan can be pinned to the
     ground at the moment it was computed and re-read from wherever the car is now.
  2. Trajectory turns the timed (x, y) waypoints into a smooth path p(T) per axis over absolute time
     (quartic least squares; the speed profile's fit also gets the car's own pose at plan_t as its
     first point, the steering geometry's fit does not), so velocity,
     tangential acceleration, heading and curvature come from derivatives instead of finite
     differences of 0.5 s-spaced points, and waypoint noise is averaged instead of amplified.
  3. TrackingController produces
       desired curvature  = path curvature at the point the car will be at after the lateral
                            delay + linearized pure-pursuit feedback on the predicted
                            cross-track / heading error (zeta ~ 0.7, speed independent)
       desired accel      = path tangential acceleration one longitudinal delay ahead
                            + speed and along-track (schedule) error feedback

Sign: everything here is x forward, y left, heading counter-clockwise, so curvature is positive to
the LEFT - the opposite of openpilot's curvature. waypointsd converts on the way in and out.

Pure math only (numpy), no messaging, so it can be tested and simulated offline.
"""
from __future__ import annotations

import math
from collections import deque
from dataclasses import dataclass

import numpy as np

# ---- timing (mirrors modeld) ----
LAT_SMOOTH_SECONDS = 0.2      # modeld uses 0.0; 0.2 lowers the lateral jerk of the feedback at no cost in error
LONG_SMOOTH_SECONDS = 0.3     # modeld.LONG_SMOOTH_SECONDS

# ---- plan handling ----
KEEP_PAST_S = 1.0             # keep already-passed waypoints this far back: they still shape the spline
MIN_HORIZON_S = 0.5           # a plan with less future than this is no plan
STOP_PATH_LEN_M = 0.5         # a plan whose points span less than this is a stop plan

# ---- lateral feedback (linearized pure pursuit on the error, around the feedforward) ----
#   kappa_fb = 2*e_y/Ld^2 + 2*sin(e_psi)/Ld, Ld = v*T  ->  zeta = 0.707, wn = sqrt(2)/T
# T must be well above the steering loop's lag. Values from the closed-loop simulator (IRiS_AV_dataset
# planning/irisav_ctrlsim, tools/tune_action.py), baseline car model: 1.0 s / 4 m was unstable below
# ~6 m/s and after a lateral offset, 2.5 s still failed with a slower steering column. Retune on the car.
LAT_FB_TIME = 3.0             # s
LAT_FB_LD_MIN = 8.0           # m, caps the gain at low speed
LAT_FB_LD_MAX = 60.0          # m
LAT_FB_FULL_SPEED = 2.0       # m/s, feedback fades in below this (heading is ill-defined at standstill)
CURV_FULL_SPEED = 1.0         # m/s, path curvature from derivatives fades in above this
MAX_CURVATURE = 0.2           # 1/m, same as drive_helpers.MAX_CURVATURE

# ---- longitudinal feedback ----
#   e_s'' = -K_V e_s' - K_S e_s  ->  wn = 0.5 rad/s, zeta = 0.8
LONG_K_V = 0.8                # 1/s, speed error gain
LONG_K_S = 0.25               # 1/s^2, along-track (schedule) error gain
LONG_FB_MIN = -2.0            # m/s^2, bounds on the feedback part only
LONG_FB_MAX = 1.0

# ---- path model ----
PATH_FIT = "lsq"              # "lsq": least squares over the kept points, "spline": interpolate exactly
FIT_DEGREE = 4                # quartic: follows an S-bend over the ~4 s of a fresh plan, still averages noise

# Add the car's own pose at plan_t as the plan's first point (see trajectory_from_plan).
# For the speed profile (v, a, schedule): yes - it pins the fit at the near end, where the commands are read.
# For the steering geometry (position, heading, curvature): no - when the car is off the plan the fit bends
# from the car to the plan, and that bend's curvature cancels the cross-track feedback (in the closed-loop
# simulator no setting with the anchor in the steering path was stable on all tests).
ANCHOR_EGO_AT_PLAN_T = True
ANCHOR_EGO_LATERAL = False

SEARCH_DT = 0.02              # s, resolution of the nearest-point search along the path


def wrap_angle(a: float) -> float:
  return (a + math.pi) % (2.0 * math.pi) - math.pi


def arc_step(x: float, y: float, psi: float, v: float, curvature: float, dt: float) -> tuple[float, float, float]:
  """Advance a pose along a constant-curvature arc (exact for constant v and curvature)."""
  ds = v * dt
  dpsi = curvature * ds
  if abs(dpsi) < 1e-6:
    return x + ds * math.cos(psi + 0.5 * dpsi), y + ds * math.sin(psi + 0.5 * dpsi), psi + dpsi
  r = 1.0 / curvature
  return x + r * (math.sin(psi + dpsi) - math.sin(psi)), y - r * (math.cos(psi + dpsi) - math.cos(psi)), psi + dpsi


class EgoOdometry:
  """Dead-reckoned ego pose in an arbitrary fixed frame, with a short history for look-back."""

  def __init__(self, history_s: float = 4.0):
    self.x = self.y = self.psi = 0.0
    self.t: float | None = None
    self.history: deque[tuple[float, float, float, float]] = deque()
    self.history_s = history_s

  def update(self, t: float, v: float, curvature: float) -> None:
    if self.t is not None:
      dt = t - self.t
      if 0.0 < dt < 0.5:
        self.x, self.y, self.psi = arc_step(self.x, self.y, self.psi, v, curvature, dt)
    self.t = t
    self.history.append((t, self.x, self.y, self.psi))
    while self.history and self.history[0][0] < t - self.history_s:
      self.history.popleft()

  def pose_at(self, t: float) -> tuple[float, float, float]:
    """Pose at time t (linear interpolation in the history, clamped at both ends)."""
    if not self.history:
      return self.x, self.y, self.psi
    if t <= self.history[0][0]:
      return self.history[0][1:]
    if t >= self.history[-1][0]:
      return self.history[-1][1:]
    ts = [h[0] for h in self.history]
    i = int(np.searchsorted(ts, t))
    t0, x0, y0, p0 = self.history[i - 1]
    t1, x1, y1, p1 = self.history[i]
    f = (t - t0) / (t1 - t0)
    return x0 + f * (x1 - x0), y0 + f * (y1 - y0), p0 + f * wrap_angle(p1 - p0)


def _spline_second_derivs(t: np.ndarray, y: np.ndarray) -> np.ndarray:
  """Second derivatives at the knots of a not-a-knot cubic spline (3 points: the parabola, 2: the line)."""
  n = len(t)
  if n < 3:
    return np.zeros(n)
  h = np.diff(t)
  A = np.zeros((n, n))
  rhs = np.zeros(n)
  for i in range(1, n - 1):
    A[i, i - 1] = h[i - 1]
    A[i, i] = 2.0 * (h[i - 1] + h[i])
    A[i, i + 1] = h[i]
    rhs[i] = 6.0 * ((y[i + 1] - y[i]) / h[i] - (y[i] - y[i - 1]) / h[i - 1])
  if n == 3:
    A[0, :2] = [1.0, -1.0]
    A[2, 1:] = [1.0, -1.0]
  else:
    # not-a-knot: third derivative continuous across the second and the second-to-last knot
    A[0, :3] = [h[1], -(h[0] + h[1]), h[0]]
    A[-1, -3:] = [h[-1], -(h[-2] + h[-1]), h[-2]]
  return np.linalg.solve(A, rhs)


class CubicSpline1D:
  """Not-a-knot cubic spline; linear extrapolation (constant end slope) outside the knots."""

  def __init__(self, t: np.ndarray, y: np.ndarray):
    self.t = np.asarray(t, dtype=float)
    self.y = np.asarray(y, dtype=float)
    self.m = _spline_second_derivs(self.t, self.y)

  def __call__(self, tq: np.ndarray) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """Value, first and second derivative at tq."""
    t, y, m = self.t, self.y, self.m
    tq = np.atleast_1d(np.asarray(tq, dtype=float))
    tc = np.clip(tq, t[0], t[-1])
    i = np.clip(np.searchsorted(t, tc, side='right') - 1, 0, len(t) - 2)
    h = t[i + 1] - t[i]
    a = (t[i + 1] - tc) / h
    b = (tc - t[i]) / h
    val = a * y[i] + b * y[i + 1] + ((a ** 3 - a) * m[i] + (b ** 3 - b) * m[i + 1]) * h * h / 6.0
    d1 = (y[i + 1] - y[i]) / h + (-(3 * a * a - 1) * m[i] + (3 * b * b - 1) * m[i + 1]) * h / 6.0
    d2 = a * m[i] + b * m[i + 1]
    # constant-velocity extrapolation outside [t0, tN]
    out = tq != tc
    if np.any(out):
      val = val + np.where(out, d1 * (tq - tc), 0.0)
      d2 = np.where(out, 0.0, d2)
    return val, d1, d2


class LeastSquaresPoly1D:
  """Least-squares polynomial in time: averages out waypoint noise instead of chasing it."""

  def __init__(self, t: np.ndarray, y: np.ndarray, degree: int):
    self.t0 = float(np.mean(t))
    self.lo, self.hi = float(t[0]), float(t[-1])
    self.p = np.polynomial.Polynomial.fit(np.asarray(t) - self.t0, np.asarray(y), degree, domain=[-1, 1], window=[-1, 1])
    self.d1, self.d2 = self.p.deriv(1), self.p.deriv(2)

  def __call__(self, tq) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    tq = np.atleast_1d(np.asarray(tq, dtype=float))
    tc = np.clip(tq, self.lo, self.hi) - self.t0
    val, d1, d2 = self.p(tc), self.d1(tc), self.d2(tc)
    out = (tq - self.t0) != tc
    if np.any(out):
      val = val + np.where(out, d1 * (tq - self.t0 - tc), 0.0)
      d2 = np.where(out, 0.0, d2)
    return val, d1, d2


def path_model(t: np.ndarray, y: np.ndarray):
  """
  Least squares with at least two points to spare (degree FIT_DEGREE, lower when points are few),
  so no single point - noisy, or the ego anchor slightly off the plan - is ever hit exactly.
  Two or three points: the line / parabola through them.
  """
  n = len(t)
  if PATH_FIT == "lsq" and n >= 4:
    return LeastSquaresPoly1D(t, y, min(FIT_DEGREE, n - 2))
  return CubicSpline1D(t, y)


@dataclass
class PathSample:
  x: np.ndarray
  y: np.ndarray
  v: np.ndarray           # speed along the path
  a: np.ndarray           # tangential acceleration
  psi: np.ndarray         # heading
  curvature: np.ndarray


class Trajectory:
  """Timed path in the odometry frame, built from one plan."""

  def __init__(self, t_abs: np.ndarray, x_w: np.ndarray, y_w: np.ndarray, stop_heading: float, is_stop: bool | None = None,
               path_points: tuple[np.ndarray, np.ndarray, np.ndarray] | None = None):
    """t_abs, x_w, y_w: the points of the timed fit (speed, acceleration, schedule) - see sample().
    path_points (t, x, y): the points of the steering geometry - see sample_path(); None: the same points."""
    self.t = np.asarray(t_abs, dtype=float)
    self.x_w = np.asarray(x_w, dtype=float)
    self.y_w = np.asarray(y_w, dtype=float)
    if is_stop is None:
      is_stop = bool(np.sum(np.hypot(np.diff(self.x_w), np.diff(self.y_w))) < STOP_PATH_LEN_M)
    self.is_stop = bool(is_stop)
    self.stop_heading = stop_heading      # tangent used when the plan is a stop plan
    self.sx = path_model(self.t, self.x_w)
    self.sy = path_model(self.t, self.y_w)
    if path_points is None:
      self.px, self.py = self.sx, self.sy
    else:
      pt, px, py = (np.asarray(v, dtype=float) for v in path_points)
      self.px, self.py = path_model(pt, px), path_model(pt, py)

  @property
  def t_end(self) -> float:
    return float(self.t[-1])

  def sample(self, tq) -> PathSample:
    """The timed fit: what the longitudinal controller reads."""
    return self._sample(self.sx, self.sy, tq)

  def sample_path(self, tq) -> PathSample:
    """The steering geometry: what the lateral controller reads."""
    return self._sample(self.px, self.py, tq)

  def _sample(self, sx, sy, tq) -> PathSample:
    x, dx, ddx = sx(tq)
    y, dy, ddy = sy(tq)
    if self.is_stop:
      z = np.zeros_like(x)
      return PathSample(np.full_like(x, self.x_w[-1]), np.full_like(y, self.y_w[-1]), z, z,
                        np.full_like(x, self.stop_heading), z)
    v = np.hypot(dx, dy)
    v_safe = np.maximum(v, 1e-3)
    a = (dx * ddx + dy * ddy) / v_safe
    psi = np.arctan2(dy, dx)
    curv = (dx * ddy - dy * ddx) / v_safe ** 3
    curv = curv * np.clip(v / CURV_FULL_SPEED, 0.0, 1.0)  # meaningless when the plan barely moves
    return PathSample(x, y, v, a, psi, np.clip(curv, -MAX_CURVATURE, MAX_CURVATURE))


def trajectory_from_plan(odom: EgoOdometry, plan_x: np.ndarray, plan_y: np.ndarray, wp_t_rel: np.ndarray,
                         odom_stamp_mono: float, age_at_stamp: float, now: float) -> Trajectory:
  """
  Pin a plan to the odometry frame.

  plan_x/plan_y: waypoints in the ego frame (x fwd, y left) of the odom stamp.
  wp_t_rel:      waypoint times relative to the plan stamp ((k+1)*0.5).
  odom_stamp_mono: the odom stamp expressed in this device's monotonic clock.
  age_at_stamp:  odom stamp - plan stamp (from the laptop's clock).
  """
  x0, y0, psi0 = odom.pose_at(odom_stamp_mono)
  c, s = math.cos(psi0), math.sin(psi0)
  x_w = x0 + c * plan_x - s * plan_y
  y_w = y0 + s * plan_x + c * plan_y
  t_abs = odom_stamp_mono - age_at_stamp + np.asarray(wp_t_rel, dtype=float)

  is_stop = bool(np.sum(np.hypot(np.diff(x_w), np.diff(y_w))) < STOP_PATH_LEN_M)

  t_wp, x_wp, y_wp = t_abs, x_w, y_w            # the planner's own points
  if ANCHOR_EGO_AT_PLAN_T and not is_stop:
    # The planner started this plan from where the car was at plan_t. That point is known here (odometry)
    # and pins the fit at the near end, where the commands are read; without it a fresh plan has no data
    # before ~0.2 s ahead and the fit is extrapolated exactly where it matters most.
    t_plan = odom_stamp_mono - age_at_stamp
    xa, ya, _ = odom.pose_at(t_plan)
    t_abs = np.concatenate([[t_plan], t_abs])
    x_w = np.concatenate([[xa], x_w])
    y_w = np.concatenate([[ya], y_w])

  keep = t_abs >= now - KEEP_PAST_S
  if t_abs[-1] - now < MIN_HORIZON_S or int(np.count_nonzero(keep)) < 2:
    raise ValueError(f"plan expired: {max(t_abs[-1] - now, 0.0):.2f}s of horizon left")
  path_points = None
  if not ANCHOR_EGO_LATERAL:
    keep_wp = t_wp >= now - KEEP_PAST_S
    if int(np.count_nonzero(keep_wp)) >= 2:     # else: steer on the anchored fit rather than on one point
      path_points = (t_wp[keep_wp], x_wp[keep_wp], y_wp[keep_wp])
  return Trajectory(t_abs[keep], x_w[keep], y_w[keep], stop_heading=psi0, is_stop=is_stop, path_points=path_points)


@dataclass
class TrackingOutput:
  curvature: float
  accel: float
  should_stop: bool
  # debug
  curvature_ff: float
  accel_ff: float
  e_lat: float            # predicted cross-track error, + = path is left of the car
  e_psi: float            # predicted heading error, + = path points left of the car
  e_s: float              # along-track error, + = car is behind schedule
  v_ref: float
  lat_t: float
  long_t: float


class TrackingController:
  def __init__(self, dt: float):
    self.dt = dt
    self.prev_curvature = 0.0
    self.prev_accel = 0.0

  def reset(self, curvature: float, accel: float) -> None:
    self.prev_curvature = curvature
    self.prev_accel = accel

  def update(self, traj: Trajectory, odom: EgoOdometry, now: float, v_ego: float, a_ego: float,
             curvature_meas: float, lat_delay: float, long_delay: float) -> TrackingOutput:
    # modeld: action_t = delay + smoothing + half a cycle (no camera-frame delay here: odometry is current)
    lat_t = lat_delay + LAT_SMOOTH_SECONDS + self.dt / 2
    long_t = long_delay + LONG_SMOOTH_SECONDS + self.dt / 2

    xe, ye, psie = odom.x, odom.y, odom.psi
    v = max(v_ego, 0.0)

    # ---------------- lateral ----------------
    if traj.is_stop:
      # no path to follow: keep the current command, the car stops along its present arc
      curvature, curv_ff, e_lat, e_psi = self.prev_curvature, 0.0, 0.0, 0.0
    else:
      # where the car will be once a command sent now takes effect
      xp, yp, psip = arc_step(xe, ye, psie, v, curvature_meas, lat_t)
      # nearest path point to that predicted pose (spatial, so schedule errors don't leak into steering)
      ts = np.arange(now - KEEP_PAST_S, max(traj.t_end, now + lat_t) + 1.0, SEARCH_DT)
      ps = traj.sample_path(ts)
      d2 = (ps.x - xp) ** 2 + (ps.y - yp) ** 2
      j = int(np.argmin(d2))
      dxp, dyp = ps.x[j] - xp, ps.y[j] - yp
      e_lat = -math.sin(psip) * dxp + math.cos(psip) * dyp
      e_psi = wrap_angle(float(ps.psi[j]) - psip)
      curv_ff = float(ps.curvature[j])

      ld = float(np.clip(LAT_FB_TIME * v, LAT_FB_LD_MIN, LAT_FB_LD_MAX))
      fb_scale = float(np.clip(v / LAT_FB_FULL_SPEED, 0.0, 1.0))
      curv_fb = fb_scale * (2.0 * e_lat / ld ** 2 + 2.0 * math.sin(e_psi) / ld)
      curvature = float(np.clip(curv_ff + curv_fb, -MAX_CURVATURE, MAX_CURVATURE))
    curvature = _smooth(curvature, self.prev_curvature, LAT_SMOOTH_SECONDS, self.dt)

    # ---------------- longitudinal ----------------
    now_s = traj.sample(np.array([now, now + long_t]))
    v_ref_now, v_ref_fut = float(now_s.v[0]), float(now_s.v[1])
    a_ff = float(now_s.a[1])                          # what the path asks for when this command lands
    tx, ty = math.cos(float(now_s.psi[0])), math.sin(float(now_s.psi[0]))
    e_s = tx * (float(now_s.x[0]) - xe) + ty * (float(now_s.y[0]) - ye)
    a_fb = float(np.clip(LONG_K_V * (v_ref_now - v) + LONG_K_S * e_s, LONG_FB_MIN, LONG_FB_MAX))
    accel = _smooth(a_ff + a_fb, self.prev_accel, LONG_SMOOTH_SECONDS, self.dt)
    stop = (v < 0.3 and accel < 0.1) or (traj.is_stop and v < 0.3) or (v_ref_fut < 0.3 and v < 0.3 and e_s < 0.5)

    self.prev_curvature, self.prev_accel = curvature, accel
    return TrackingOutput(curvature, accel, bool(stop), curv_ff, a_ff, e_lat, e_psi, e_s, v_ref_now, lat_t, long_t)


def _smooth(val: float, prev: float, tau: float, dt: float) -> float:
  if tau <= 0:
    return float(val)
  alpha = 1.0 - math.exp(-dt / tau)
  return float(alpha * val + (1.0 - alpha) * prev)
