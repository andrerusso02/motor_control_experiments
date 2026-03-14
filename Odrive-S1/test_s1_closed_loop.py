#!/usr/bin/env python3
import math
import time
import odrive
from odrive.enums import AxisState, ControlMode, InputMode, ProcedureResult
from odrive.utils import dump_errors, request_state

# Find a connected ODrive
print("waiting for ODrive...")
odrv0 = odrive.find_sync()
print(f"found ODrive {odrv0._dev.serial_number}")

axis = odrv0.axis0

# 1. Start Full Calibration Sequence
print("Starting calibration...")
request_state(axis, AxisState.FULL_CALIBRATION_SEQUENCE)

# Wait for calibration to finish
while axis.current_state != AxisState.IDLE:
    time.sleep(0.1)

if axis.procedure_result != ProcedureResult.SUCCESS:
    print(f"Calibration failed! Result: {axis.procedure_result}")
    dump_errors(odrv0)
    exit()

print("Calibration successful.")

# 2. Configure Controller
axis.controller.config.input_mode = InputMode.PASSTHROUGH
axis.controller.config.control_mode = ControlMode.POSITION_CONTROL

# 3. Enter Closed Loop Control
try:
    print("Entering closed loop control...")
    request_state(axis, AxisState.CLOSED_LOOP_CONTROL)
    
    # Wait for state to change
    start_wait = time.monotonic()
    while axis.current_state != AxisState.CLOSED_LOOP_CONTROL:
        if time.monotonic() - start_wait > 2.0:
            raise TimeoutError("Failed to enter CLOSED_LOOP_CONTROL")
        time.sleep(0.1)
    
    p0 = axis.controller.input_pos
    t0 = time.monotonic()
    
    while axis.current_state == AxisState.CLOSED_LOOP_CONTROL:
        setpoint = p0 + 4.0 * math.sin((time.monotonic() - t0) * 2)
        print(f"goto {setpoint:.3f}")
        axis.controller.input_pos = setpoint
        time.sleep(0.01)

except KeyboardInterrupt:
    print("\nUser interrupted.")
except Exception as e:
    print(f"Got exception: {e}")
finally:
    print("Returning to IDLE.")
    request_state(axis, AxisState.IDLE)
    dump_errors(odrv0)