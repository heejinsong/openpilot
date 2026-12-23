#!/usr/bin/env python3
"""
waypointsd: external timed waypoints (imu_link) -> delay-compensated curvature + accel for controlsd.

Input: UDP Float64MultiArray layout (x,y only) from the laptop ROS2 bridge.
  [version, t_sec, t_nsec, plan_sec, plan_nsec, n, x0,y0, ..., x7,y7]
  frame = imu_link (x forward, y left) at the odom stamp t; waypoint k targets plan_t + (k+1)*0.5 s.

Output, like modeld's `action` (see trajectory.py for the math):
  lateralManeuverPlan.desiredCurvature  curvature needed one lateral delay from now
  longitudinalPlan.aTarget / shouldStop acceleration needed one longitudinal delay from now
controlsd turns these into torque/angle and accel commands exactly as it does for the E2E model.

Sign: the plan and trajectory.py are x forward, y left, so their curvature is positive to the LEFT.
openpilot's curvature (controlsState.curvature, desiredCurvature) is positive to the RIGHT. Both are
converted here, at the boundary: the measured curvature on the way in, the command on the way out.

Timing: plans arrive already aged (t - plan_t, both laptop clock, ~2.3 s with the E2E planner) plus
WAYPOINTS_TRANSIT_S (laptop-to-device latency, default 0.03). Each plan is pinned to the ground with
the device's own odometry at its odom stamp, so the car's motion during transit and between plans is
accounted for, and the path is sampled at the absolute time each command will take effect.

Plan loss (nothing fresh for WAYPOINT_TIMEOUT_S, or the plan's horizon used up): lateral hands back
to the E2E model (lateralManeuverPlan invalid, as before) and the car decelerates at LOSS_DECEL to a
stop instead of holding speed. The onroad debug alert says so.

Fallback: WAYPOINTS_MOCK=1 -> straight-line mock at the current speed.
When WaypointMode is on, plannerd is stopped; this process owns longitudinalPlan and driverAssistance.
"""
from __future__ import annotations

import os
import socket
import time

import numpy as np

from openpilot.cereal import messaging
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from opendbc.car.structs import car
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL, Priority, Ratekeeper, config_realtime_process
from openpilot.common.swaglog import cloudlog
from openpilot.tools.waypoints.plan_msg import DT_WAYPOINT, UnpackedPlan, unpack_plan_bytes
from openpilot.tools.waypoints.trajectory import EgoOdometry, TrackingController, Trajectory, trajectory_from_plan

N_WAYPOINTS = 8
T_WAYPOINTS = (np.arange(N_WAYPOINTS, dtype=float) + 1.0) * DT_WAYPOINT  # 0.5 .. 4.0

# No new plan for this long -> plan lost. Between plans the last one is still followed (it is timed and
# pinned to the ground, and a fresh plan covers ~3.7 s), so this only has to outlast the planner's gaps:
# 1.0 s rides out one or two missed plans at 3 Hz. The horizon check in active() still applies.
WAYPOINT_TIMEOUT_S = float(os.environ.get("WAYPOINTS_TIMEOUT_S", "1.0"))
END_MARGIN_S = 0.1            # plan lost once less than this is left of its horizon
LOSS_DECEL = -1.0             # m/s^2 while no plan
LOSS_JERK = 1.0               # m/s^3 ramp into LOSS_DECEL

# The hop from the odom stamp t to arrival here (republish tick + ROS hops + UDP) is not measurable
# without clock sync, so it is a settable constant.
TRANSIT_S = float(os.environ.get("WAYPOINTS_TRANSIT_S", "0.03"))

UDP_PORT = int(os.environ.get("WAYPOINTS_UDP_PORT", "9845"))
USE_MOCK = os.environ.get("WAYPOINTS_MOCK", "0") == "1"


class WaypointFollower:
  """Owns the odometry, the current trajectory and the tracking controller."""

  def __init__(self, dt: float = DT_MDL):
    self.odom = EgoOdometry()
    self.ctrl = TrackingController(dt)
    self.traj: Trajectory | None = None
    self.last_recv_mono = -1e9
    self.plan_latency = 0.0       # t - plan_t of the last plan (planner latency, laptop clock)
    self.dt = dt

  def update_odometry(self, now: float, v_ego: float, curvature_meas: float) -> None:
    self.odom.update(now, v_ego, curvature_meas)

  def update_from_plan(self, plan: UnpackedPlan, recv_mono: float) -> None:
    if plan.n != N_WAYPOINTS:
      raise ValueError(f"expected n={N_WAYPOINTS}, got {plan.n}")
    age = max(plan.odom_t_s - plan.plan_t_s, 0.0)
    self.traj = trajectory_from_plan(self.odom, plan.x, plan.y, plan.waypoint_times_from_plan(),
                                     odom_stamp_mono=recv_mono - TRANSIT_S, age_at_stamp=age, now=recv_mono)
    self.last_recv_mono = recv_mono
    self.plan_latency = age

  def update_mock(self, now: float, v_ego: float) -> None:
    v = max(v_ego, 1.0)
    self.traj = trajectory_from_plan(self.odom, T_WAYPOINTS * v, np.zeros(N_WAYPOINTS), T_WAYPOINTS,
                                     odom_stamp_mono=now, age_at_stamp=0.0, now=now)
    self.last_recv_mono = now

  def plan_age(self, now: float) -> float:
    return now - self.last_recv_mono

  def active(self, now: float) -> bool:
    return (self.traj is not None and self.plan_age(now) <= WAYPOINT_TIMEOUT_S
            and self.traj.t_end - now > END_MARGIN_S)


def _drain_udp(sock: socket.socket, follower: WaypointFollower) -> bool:
  got = False
  while True:
    try:
      blob, _addr = sock.recvfrom(4096)
    except BlockingIOError:
      break
    try:
      follower.update_from_plan(unpack_plan_bytes(blob), time.monotonic())
      got = True
    except ValueError as e:
      cloudlog.warning(f"waypointsd bad UDP plan: {e}")
  return got


def _open_udp(port: int) -> socket.socket:
  sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
  sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
  sock.bind(("0.0.0.0", port))
  sock.setblocking(False)
  cloudlog.info(f"waypointsd listening UDP 0.0.0.0:{port}")
  return sock


def main():
  config_realtime_process(5, Priority.CTRL_LOW)  # plannerd's slot, plannerd is off in WaypointMode

  params = Params()
  cloudlog.info("waypointsd is waiting for CarParams")
  CP = messaging.log_from_bytes(params.get("CarParams", block=True), car.CarParams)

  sm = messaging.SubMaster(['carState', 'carControl', 'controlsState', 'lateralDelay'])
  # plannerd is off in WaypointMode, so we also own driverAssistance (selfdrived requires it alive)
  pm = messaging.PubMaster(['lateralManeuverPlan', 'longitudinalPlan', 'driverAssistance', 'alertDebug'])

  follower = WaypointFollower(DT_MDL)
  udp_sock = None if USE_MOCK else _open_udp(UDP_PORT)
  if USE_MOCK:
    cloudlog.warning("waypointsd WAYPOINTS_MOCK=1 — using straight mock, not ROS2")

  a_loss = 0.0
  rk = Ratekeeper(1.0 / DT_MDL, print_delay_threshold=None)
  while True:
    sm.update(0)
    now = time.monotonic()

    CS = sm['carState']
    v_ego = max(CS.vEgo, 0.0)
    a_ego = float(CS.aEgo)
    curvature_meas = -float(sm['controlsState'].curvature)  # openpilot: + = right -> trajectory.py: + = left
    lat_delay = float(sm['lateralDelay'].lateralDelay) if sm.seen['lateralDelay'] else CP.steerActuatorDelay + 0.2
    long_delay = float(CP.longitudinalActuatorDelay)

    follower.update_odometry(now, v_ego, curvature_meas)
    if USE_MOCK:
      follower.update_mock(now, v_ego)
    elif udp_sock is not None:
      _drain_udp(udp_sock, follower)

    long_enabled = bool(sm['carControl'].longActive)
    lat_active = bool(sm['carControl'].latActive)
    age = follower.plan_age(now)

    if not long_enabled:
      # like plannerd on long_control_off: start from the measured state when control begins
      follower.ctrl.reset(curvature_meas, float(np.clip(a_ego, ACCEL_MIN, ACCEL_MAX)))

    out = None
    if follower.active(now) and follower.traj is not None:
      out = follower.ctrl.update(follower.traj, follower.odom, now, v_ego, a_ego, curvature_meas, lat_delay, long_delay)

    alert_msg = messaging.new_message('alertDebug')
    alert_msg.valid = True
    lat_msg = messaging.new_message('lateralManeuverPlan')
    long_msg = messaging.new_message('longitudinalPlan')
    long_msg.valid = True
    long_plan = long_msg.longitudinalPlan

    if out is not None:
      a_target = float(np.clip(out.accel, ACCEL_MIN, ACCEL_MAX))
      a_loss = a_target
      lat_msg.valid = lat_active
      if lat_active:
        lat_msg.lateralManeuverPlan.desiredCurvature = -float(out.curvature)  # + = left -> openpilot: + = right
      long_plan.aTarget = a_target
      long_plan.shouldStop = out.should_stop
      long_plan.allowThrottle = True
      alert_msg.alertDebug.alertText1 = f'wp κ={-out.curvature:+.4f} a={a_target:+.2f} {"STOP" if follower.traj and follower.traj.is_stop else ""}'
      alert_msg.alertDebug.alertText2 = (f'ey={out.e_lat:+.2f}m eψ={np.degrees(out.e_psi):+.1f}° es={out.e_s:+.1f}m '
                                         f'vref={out.v_ref * 3.6:.0f} lat={follower.plan_latency:.2f}s age={age * 1000:.0f}ms')
    else:
      # plan lost: E2E keeps steering, we brake gently to a stop
      if not long_enabled:
        a_loss = 0.0
      a_loss = max(LOSS_DECEL, min(a_loss, 0.0) - LOSS_JERK * DT_MDL)
      follower.ctrl.reset(curvature_meas, a_loss)
      lat_msg.valid = False
      long_plan.aTarget = a_loss
      long_plan.shouldStop = bool(v_ego < 0.3)
      long_plan.allowThrottle = False
      alert_msg.alertDebug.alertText1 = 'waypointsd: no plan - slowing down'
      alert_msg.alertDebug.alertText2 = f'udp:{UDP_PORT} age={min(age, 99.0):.2f}s mock={int(USE_MOCK)}'

    long_plan.allowBrake = True
    long_plan.hasLead = False
    long_plan.speeds = [float(out.v_ref) if out is not None else 0.0]
    long_plan.accels = [float(long_plan.aTarget)]
    pm.send('lateralManeuverPlan', lat_msg)
    pm.send('longitudinalPlan', long_msg)
    pm.send('alertDebug', alert_msg)

    # no lane departure warnings in WaypointMode, but selfdrived needs the message alive at 20 Hz
    assistance_msg = messaging.new_message('driverAssistance')
    assistance_msg.valid = True
    pm.send('driverAssistance', assistance_msg)

    rk.keep_time()


if __name__ == '__main__':
  main()
