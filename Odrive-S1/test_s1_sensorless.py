import time
import odrive
from odrive.enums import *
from odrive.utils import dump_errors  # Add this import

def exit_if_error(odrv):
    if odrv.axis0.active_errors != 0:
        print(f"Axis 0 Error: {odrv.axis0.error}")
        dump_errors(odrv)
        exit(1)

def update_sensorless_odrive():

    odrv0 = odrive.find_sync()
    odrv0.clear_errors()  # Clear any old errors preventing movement
    axis = odrv0.axis0


# 1. Motor Configuration
    axis.config.motor.pole_pairs = 18
    axis.config.motor.torque_constant = 8.27 / 90.0

    # 2. Power Supply Limits (22V, 10A)
    odrv0.config.dc_bus_undervoltage_trip_level = 10.0
    odrv0.config.dc_bus_overvoltage_trip_level = 24.0  
    odrv0.config.dc_max_positive_current = 9.5         
    odrv0.config.dc_max_negative_current = -0.05        

    # 3. Brake Resistor Configuration (Firmware v0.6+)
    odrv0.config.brake_resistor0.enable = True
    odrv0.config.brake_resistor0.resistance = 2.0      # IMPORTANT: Replace with your resistor's exact ohm value

    # 4. Phase Current Limits
    axis.config.motor.current_soft_max = 20.0
    axis.config.motor.current_hard_max = 25.0
    axis.config.motor.calibration_current = 10.0       

    # 5. Enable Sensorless Estimator
    axis.config.load_encoder = EncoderId.SENSORLESS_ESTIMATOR
    axis.config.commutation_encoder = EncoderId.SENSORLESS_ESTIMATOR

# 6. Open-Loop Spin-Up Parameters (Corrected)
    axis.config.sensorless_ramp.current = 10.0
    axis.config.sensorless_ramp.ramp_time = 0.4
    axis.config.sensorless_ramp.ramp_distance = 3.14
    axis.config.sensorless_ramp.accel = 1.0
    axis.config.sensorless_ramp.vel = 1.0

# 7. Control Mode
    axis.controller.config.control_mode = ControlMode.VELOCITY_CONTROL
    axis.controller.config.input_mode = InputMode.VEL_RAMP
    axis.controller.config.vel_limit = 50.0
    
    # Define the acceleration rate (turns/second^2)
    axis.controller.config.vel_ramp_rate = 2.

    # 8. Calibration & Save
    print("Calibrating motor...")
    axis.requested_state = AxisState.MOTOR_CALIBRATION
    while axis.current_state != AxisState.IDLE:
        time.sleep(0.1)

    print(f"Phase Resistance: {axis.config.motor.phase_resistance} Ohms")
    print(f"Phase Inductance: {axis.config.motor.phase_inductance} Henrys")

    target_vel = 12.
    print(f"Setting target velocity to {target_vel} turns/s")
    axis.controller.input_vel = target_vel


    exit_if_error(odrv0)

    
    # 9. Enter Closed Loop
    axis.requested_state = AxisState.CLOSED_LOOP_CONTROL
    time.sleep(1)
    
    # # Check for errors after entering closed loop
    exit_if_error(odrv0)

    dump_errors(odrv0)  # Dump any errors for debugging
    


if __name__ == "__main__":
    update_sensorless_odrive()