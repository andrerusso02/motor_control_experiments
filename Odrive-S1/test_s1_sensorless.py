import time
import odrive
from odrive.enums import *
from odrive.utils import dump_errors
import math

def exit_if_error(odrv):
    if odrv.axis0.active_errors != 0:
        print(f"Axis 0 Error: {odrv.axis0.active_errors}")
        dump_errors(odrv)
        exit(1)

def update_sensorless_odrive():
    print("Finding ODrive...")
    odrv0 = odrive.find_sync()
    dump_errors(odrv0)
    odrv0.clear_errors()  
    axis = odrv0.axis0

    # 1. Motor Configuration
    pole_pairs = 18
    axis.config.motor.pole_pairs = pole_pairs
    axis.config.motor.torque_constant = 8.27 / 90.0

    # 2. Power Supply Limits
    odrv0.config.dc_bus_undervoltage_trip_level = 10.0
    odrv0.config.dc_bus_overvoltage_trip_level = 28.0  
    odrv0.config.dc_max_positive_current = 9.5         
    odrv0.config.dc_max_negative_current = -0.05        
    
    
    axis.config.motor.resistance_calib_max_voltage = 5.0 # Default is often 2.0
    # 3. Brake Resistor Configuration
    odrv0.config.brake_resistor0.enable = True
    odrv0.config.brake_resistor0.resistance = 2.0      
    odrv0.config.brake_resistor0.enable_dc_bus_voltage_feedback = True
    odrv0.config.brake_resistor0.dc_bus_voltage_feedback_ramp_start = 23.0
    odrv0.config.brake_resistor0.dc_bus_voltage_feedback_ramp_end = 25.0

    # 4. Calibration & Flux Linkage (Required prior to sensorless mode)
    axis.config.motor.calibration_current = 10.0       

    print("Calibrating motor...")
    axis.requested_state = AxisState.MOTOR_CALIBRATION
    while axis.current_state != AxisState.IDLE:
        time.sleep(0.1)
    
    dump_errors(odrv0)
    exit_if_error(odrv0)

# 5. Apply Tuned Sensorless Parameters for KV90
    axis.controller.config.vel_gain = 0.05          # Increased from 0.01
    axis.controller.config.vel_integrator_gain = 0.25 # Increased from 0.05
    axis.controller.config.control_mode = ControlMode.VELOCITY_CONTROL
    
    # 6. Sensorless Ramp Configuration
    axis.config.sensorless_ramp.current = 10.0
    axis.config.sensorless_ramp.vel = 400.0         # Increased from 100.0
    axis.config.sensorless_ramp.accel = 100.0
    # 7. Velocity and Current Limits based on guide formulas
    vel_limit_min = axis.config.sensorless_ramp.vel / (2 * math.pi * pole_pairs)
    axis.controller.config.vel_limit = vel_limit_min + 10.0 
    
    axis.config.motor.current_soft_max = 2.0 * axis.config.sensorless_ramp.current
    axis.config.motor.current_hard_max = axis.config.motor.current_soft_max + 5.0

    # 8. Assign Encoders
    axis.config.load_encoder = EncoderId.SENSORLESS_ESTIMATOR
    dump_errors(odrv0)
    axis.config.commutation_encoder = EncoderId.SENSORLESS_ESTIMATOR
    dump_errors(odrv0)

    # 9. Start Sensorless Open-Loop Ramp to Closed-Loop
    print("Starting sensorless ramp to closed-loop...")
    axis.requested_state = AxisState.CLOSED_LOOP_CONTROL

    while True:
        print(f"estimated velocity (rev/s): {axis.vel_estimate:.2f}")
        time.sleep(0.1)


if __name__ == "__main__":
    update_sensorless_odrive()