import sys
import os

# Add the build/lib directory to the Python path
sys.path.append(os.path.join(os.path.dirname(__file__), "../build/lib"))

import pyugv_sdk as ugv
import ipdb; ipdb.set_trace()
def main():
    # Create a RangerRobot instance with the desired variant
    robot = ugv.RangerRobot(ugv.Variant.kRangerMiniV1)

    # Connect to the robot via CAN interface
    can_interface = "can0"  # Replace with your CAN interface name
    if robot.connect(can_interface):
        print(f"Successfully connected to the robot via {can_interface}")
    else:
        print(f"Failed to connect to the robot via {can_interface}")
        return

    # Enable commanded mode
    robot.enable_commanded_mode()
    print("Commanded mode enabled.")

    # Request the robot's firmware version
    version = robot.request_version()
    print(f"Robot firmware version: {version}")

    # Set the motion mode
    robot.set_motion_mode(ugv.MotionMode.kDualAckerman)
    print("Motion mode set to Dual Ackerman.")

    # Send a motion command
    linear_velocity = 1.0  # meters per second
    steering_angle = 0.5   # radians
    angular_velocity = 0.1 # radians per second
    robot.set_motion_command(linear_velocity, steering_angle, angular_velocity)
    print(f"Motion command sent: linear_velocity={linear_velocity}, steering_angle={steering_angle}, angular_velocity={angular_velocity}")

    # Retrieve and print the robot's state
    state = robot.get_robot_state()
    print("Robot State:")
    print(f"  System State: {state.system_state}")
    print(f"  Motion State: {state.motion_state}")
    print(f"  Light State: {state.light_state}")
    print(f"  RC State: {state.rc_state}")
    print(f"  Odometry: {state.odometry}")

    # Retrieve and print the actuator state
    actuator_state = robot.get_actuator_state()
    print("Actuator State:")
    print(f"  Motor Angles: {actuator_state.motor_angles}")
    print(f"  Motor Speeds: {actuator_state.motor_speeds}")

    # Retrieve and print the common sensor state
    sensor_state = robot.get_common_sensor_state()
    print("Common Sensor State:")
    print(f"  BMS Basic State: {sensor_state.bms_basic_state}")
    print(f"  BMS Extended State: {sensor_state.bms_extended_state}")

    # Reset the robot state
    robot.reset_robot_state()
    print("Robot state reset.")

if __name__ == "__main__":
    main()