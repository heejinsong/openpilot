# Waypoint follow mode (external planner -> controlsd)

## On comma
1. Enable **Alpha Longitudinal** and **Waypoint Mode** (Developer settings).
2. Engage with SET/RES as usual.
3. `waypointsd` listens on **UDP port 9845** for planner plans.

Mock (no network): `WAYPOINTS_MOCK=1` in the process environment.

## What waypointsd sends (delay-compensated, like modeld's `action`)
`trajectory.py` pins each plan to the ground with the device's own odometry (vEgo + measured
curvature), fits a smooth timed path through the waypoints, and outputs what is needed one actuator
delay from now:
- `lateralManeuverPlan.desiredCurvature` = path curvature at the point the car reaches after
  `lateralDelay` (lagd) + feedback on the predicted cross-track / heading error
  (the plan is y = left; openpilot curvature is positive to the right, `waypointsd` converts both ways)
- `longitudinalPlan.aTarget` = path acceleration `longitudinalActuatorDelay + 0.3 s` ahead
  + speed / schedule-error feedback

No plan for 1.0 s (`WAYPOINTS_TIMEOUT_S`) or the last plan's horizon used up: lateral falls back to the E2E model, longitudinal brakes at 1 m/s^2 to a stop.
Plans may arrive slower than the 20 Hz output (e.g. 3 Hz): each cycle re-reads the last plan at the
current time and pose, so the delay compensation stays current between plans.
Onroad debug alert: `wp κ a`, then cross-track `ey`, heading `eψ`, schedule `es` errors and plan age.

Offline checks (no car): `pytest openpilot/tools/waypoints/test_trajectory.py`

## On AV laptop (ROS2, same WiFi)
```bash
# source ROS2 + your irisav workspace
python3 openpilot/tools/waypoints/ros2_to_comma_waypoints.py --comma-ip <COMMA_IP>
```

Subscribes `/irisav_viewer/planner/trajectory` (`Float64MultiArray`) and UDP-sends the same `data` doubles to comma.

## Packet layout
See `plan_msg.py` — same as `pack_plan` / `unpack_plan`:
`[version, t_sec, t_nsec, plan_sec, plan_nsec, n, x0,y0,...,x7,y7]` in `imu_link`.

No cereal `bridge` required (unlike laptop joystick ZMQ). Firewall must allow UDP 9845 to the comma.
