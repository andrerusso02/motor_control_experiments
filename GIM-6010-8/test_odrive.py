# import odrive


# from odrive.enums import AxisState, ControlMode, EncoderId
# from odrive.utils import request_state


# import math
# import time

# odrv0 = odrive.find_sync()

# odrv0.axis0.controller.config.control_mode = ControlMode.POSITION_CONTROL
# odrv0.axis0.requested_state = AxisState.CLOSED_LOOP_CONTROL


# # odrv0.axis0.controller.config.vel_integrator_gain = 0
# # odrv0.axis0.controller.config.vel_gain = 0.2
# # odrv0.axis0.controller.config.pos_gain = 40.0
# # odrv0.axis0.motor.config.current_lim = 0.5

# p0 = odrv0.axis0.controller.input_pos
# t0 = time.monotonic()
# while odrv0.axis0.current_state == AxisState.CLOSED_LOOP_CONTROL:
#     setpoint = p0 + 1.0 * math.sin((time.monotonic() - t0) * 1.) # [rev]
#     print(f"current (A): {odrv0.axis0.motor.current_control.Iq_measured:.2f}, setpoint (rev): {setpoint:.2f}")
#     odrv0.axis0.controller.input_pos = setpoint
#     time.sleep(0.01)


# import odrive
# from odrive.enums import *
# import time

# odrv0 = odrive.find_any()

# # Ensure torque constant is set (example value)
# odrv0.axis0.motor.config.torque_constant = 0.0827

# # Setup Torque Control
# odrv0.axis0.controller.config.control_mode = ControlMode.TORQUE_CONTROL
# odrv0.axis0.requested_state = AxisState.CLOSED_LOOP_CONTROL



# try:
#     print("Motor is now in Torque Control. Try moving it.")
#     while True:
#         # Command 0.05 Nm of torque
#         odrv0.axis0.controller.input_torque = 4
#         time.sleep(1)
# except KeyboardInterrupt:
#     odrv0.axis0.requested_state = AxisState.IDLE





import odrive
from odrive.enums import *


odrv0 = odrive.find_any()
odrv0.clear_errors()

# print(odrv0.axis0.motor.config.phase_resistance)
# print(odrv0.axis0.motor.config.phase_inductance)

# 1. Enable Sensorless Mode
odrv0.axis0.config.enable_sensorless_mode = True

# 2. Configure the Ramp (The "blind" startup)
odrv0.axis0.config.sensorless_ramp.vel = 10.0    # Target speed to hand over to closed loop (turns/s)
odrv0.axis0.config.sensorless_ramp.accel = 0.5  # How fast to speed up during the ramp
odrv0.axis0.config.sensorless_ramp.current = 1.0 # Amps to use during the ramp

# 3. Controller Setup
odrv0.axis0.controller.config.control_mode = ControlMode.VELOCITY_CONTROL

# 4. Start
odrv0.axis0.requested_state = AxisState.CLOSED_LOOP_CONTROL

# 5. Command a speed (Must be higher than sensorless_ramp.vel to be stable)
odrv0.axis0.controller.input_vel = 10.0