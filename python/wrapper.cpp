#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/chrono.h> 
#include "ugv_sdk/mobile_robot/ranger_robot.hpp"
#include "ugv_sdk/details/interface/agilex_message.h"
#include "ugv_sdk/details/interface/agilex_types.h"

namespace py = pybind11;
using namespace westonrobot;

PYBIND11_MODULE(pyugv_sdk, m) {
    // Expose the Variant enum
    py::enum_<RangerRobot::Variant>(m, "Variant")
        .value("kRangerMiniV1", RangerRobot::Variant::kRangerMiniV1)
        .value("kRangerMiniV2", RangerRobot::Variant::kRangerMiniV2)
        .value("kRangerMiniV3", RangerRobot::Variant::kRangerMiniV3)
        .value("kRanger", RangerRobot::Variant::kRanger);

    // Expose the MotionMode enum
    py::enum_<RangerInterface::MotionMode>(m, "MotionMode")
        .value("kDualAckerman", RangerInterface::MotionMode::kDualAckerman)
        .value("kParallel", RangerInterface::MotionMode::kParallel)
        .value("kSpinning", RangerInterface::MotionMode::kSpinning)
        .value("kPark", RangerInterface::MotionMode::kPark)
        .value("kSideSlip", RangerInterface::MotionMode::kSideSlip);

    // Expose the AgxLightMode enum
    py::enum_<AgxLightMode>(m, "AgxLightMode")
        .value("CONST_OFF", AgxLightMode::CONST_OFF)
        .value("CONST_ON", AgxLightMode::CONST_ON)
        .value("BREATH", AgxLightMode::BREATH)
        .value("CUSTOM", AgxLightMode::CUSTOM);

    // Expose the AgxVehicleState enum
    py::enum_<AgxVehicleState>(m, "AgxVehicleState", "An enum for the vehicle state")
    .value("NORMAL", VEHICLE_STATE_NORMAL)
    .value("ESTOP", VEHICLE_STATE_ESTOP)
    .value("EXCEPTION", VEHICLE_STATE_EXCEPTION);

    // Expose the AgxControlMode enum
    py::enum_<AgxControlMode>(m, "AgxControlMode")
        .value("CONTROL_MODE_STANDBY", AgxControlMode::CONTROL_MODE_STANDBY)
        .value("CONTROL_MODE_CAN", AgxControlMode::CONTROL_MODE_CAN)
        .value("CONTROL_MODE_UART", AgxControlMode::CONTROL_MODE_UART)
        .value("CONTROL_MODE_RC", AgxControlMode::CONTROL_MODE_RC);

    // Expose the AgxBrakeMode enum
    py::enum_<AgxBrakeMode>(m, "AgxBrakeMode")
        .value("BRAKE_MODE_UNLOCK", AgxBrakeMode::BRAKE_MODE_UNLOCK)
        .value("BRAKE_MODE_LOCK", AgxBrakeMode::BRAKE_MODE_LOCK);

    // Expose the AgxRcSwitchState enum
    py::enum_<AgxRcSwitchState>(m, "AgxRcSwitchState")
        .value("RC_SWITCH_UP", AgxRcSwitchState::RC_SWITCH_UP)
        .value("RC_SWITCH_MIDDLE", AgxRcSwitchState::RC_SWITCH_MIDDLE)
        .value("RC_SWITCH_DOWN", AgxRcSwitchState::RC_SWITCH_DOWN);

    // Expose the AgxLightOperation struct
    py::class_<AgxLightOperation>(m, "AgxLightOperation", "Struct for a single light operation")
        .def(py::init<>())
        .def_readwrite("mode", &AgxLightOperation::mode)
        .def_readwrite("custom_value", &AgxLightOperation::custom_value);

    // Expose the SystemStateMessage struct
    py::class_<SystemStateMessage>(m, "SystemStateMessage")
        .def_readwrite("vehicle_state", &SystemStateMessage::vehicle_state)
        .def_readwrite("control_mode", &SystemStateMessage::control_mode)
        .def_readwrite("battery_voltage", &SystemStateMessage::battery_voltage)
        .def_readwrite("error_code", &SystemStateMessage::error_code);

    // Expose the MotionStateMessage struct
    py::class_<MotionStateMessage>(m, "MotionStateMessage")
        .def_readwrite("linear_velocity", &MotionStateMessage::linear_velocity)
        .def_readwrite("angular_velocity", &MotionStateMessage::angular_velocity)
        .def_readwrite("lateral_velocity", &MotionStateMessage::lateral_velocity)
        .def_readwrite("steering_angle", &MotionStateMessage::steering_angle);

    // Expose the LightCommandMessage struct
    py::class_<LightCommandMessage>(m, "LightCommandMessage", "The complete command message for controlling lights")
        .def(py::init<>())
        .def_readwrite("enable_cmd_ctrl", &LightCommandMessage::enable_cmd_ctrl, "Master switch to enable/disable light control from commands")
        .def_readwrite("front_light", &LightCommandMessage::front_light, "Settings for the front light")
        .def_readwrite("rear_light", &LightCommandMessage::rear_light, "Settings for the rear light");
    // Alias LightStateMessage to LightCommandMessage
    m.attr("LightStateMessage") = m.attr("LightCommandMessage");

    py::class_<MotionModeStateMessage>(m, "MotionModeStateMessage", "Represents the motion mode state of the robot.")
        .def(py::init<>())
        .def_readwrite("motion_mode", &MotionModeStateMessage::motion_mode,
                    "The current motion mode of the robot.")
        .def_readwrite("mode_changing", &MotionModeStateMessage::mode_changing,
                    "Flag indicating if the mode is currently in transition.");
        
    py::class_<OdometryMessage>(m, "OdometryMessage", "Represents odometry data from the wheel encoders.")
        .def(py::init<>())
        .def_readwrite("left_wheel", &OdometryMessage::left_wheel,
                    "Distance traveled by the left wheel")
        .def_readwrite("right_wheel", &OdometryMessage::right_wheel,
                    "Distance traveled by the right wheel");
    // Bind the MotorAngleMessage struct
    py::class_<MotorAngleMessage>(m, "MotorAngleMessage", "Represents the angles of motors 5 through 8.")
        .def(py::init<>())
        .def_readwrite("angle_5", &MotorAngleMessage::angle_5, "Angle of motor 5, typically in degrees or radians.")
        .def_readwrite("angle_6", &MotorAngleMessage::angle_6, "Angle of motor 6, typically in degrees or radians.")
        .def_readwrite("angle_7", &MotorAngleMessage::angle_7, "Angle of motor 7, typically in degrees or radians.")
        .def_readwrite("angle_8", &MotorAngleMessage::angle_8, "Angle of motor 8, typically in degrees or radians.");

    // Bind the MotorSpeedMessage struct
    py::class_<MotorSpeedMessage>(m, "MotorSpeedMessage", "Represents the speeds of motors 1 through 4.")
        .def(py::init<>())
        .def_readwrite("speed_1", &MotorSpeedMessage::speed_1, "Speed of motor 1, typically in rad/s or deg/s.")
        .def_readwrite("speed_2", &MotorSpeedMessage::speed_2, "Speed of motor 2, typically in rad/s or deg/s.")
        .def_readwrite("speed_3", &MotorSpeedMessage::speed_3, "Speed of motor 3, typically in rad/s or deg/s.")
        .def_readwrite("speed_4", &MotorSpeedMessage::speed_4, "Speed of motor 4, typically in rad/s or deg/s.");
    // Bind the ActuatorHSStateMessage struct
    py::class_<ActuatorHSStateMessage>(m, "ActuatorHSStateMessage", "Represents the high-speed state of a single actuator/motor.")
        .def(py::init<>())
        .def_readwrite("motor_id", &ActuatorHSStateMessage::motor_id, "The unique identifier for the motor (0-255).")
        .def_readwrite("rpm", &ActuatorHSStateMessage::rpm, "The speed of the motor in revolutions per minute (RPM).")
        .def_readwrite("current", &ActuatorHSStateMessage::current, "The electrical current being drawn by the motor, typically in Amperes.")
        .def_readwrite("pulse_count", &ActuatorHSStateMessage::pulse_count, "The cumulative count from the motor's encoder pulse sensor.");
    // Bind the ActuatorLSStateMessage struct
    py::class_<ActuatorLSStateMessage>(m, "ActuatorLSStateMessage", "Represents the low-speed state of a single actuator/motor.")
        .def(py::init<>())
        .def_readwrite("motor_id", &ActuatorLSStateMessage::motor_id, "The unique identifier for the motor (0-255).")
        .def_readwrite("driver_voltage", &ActuatorLSStateMessage::driver_voltage, "The input voltage of the motor driver, in Volts.")
        .def_readwrite("driver_temp", &ActuatorLSStateMessage::driver_temp, "The temperature of the motor driver electronics, in Celsius.")
        .def_readwrite("motor_temp", &ActuatorLSStateMessage::motor_temp, "The temperature of the motor itself, in Celsius.")
        .def_readwrite("driver_state", &ActuatorLSStateMessage::driver_state, "A code representing the driver's operational state (e.g., error flags).");
    
    // Bind the BmsBasicMessage struct
    py::class_<BmsBasicMessage>(m, "BmsBasicMessage", "Represents basic data from the Battery Management System (BMS).")
        .def(py::init<>())
        .def_readwrite("battery_soc", &BmsBasicMessage::battery_soc,
                    "State of Charge (SoC) of the battery, as a percentage (0-100).")
        .def_readwrite("battery_soh", &BmsBasicMessage::battery_soh,
                    "State of Health (SoH) of the battery, as a percentage (0-100).")
        .def_readwrite("voltage", &BmsBasicMessage::voltage,
                    "Current battery pack voltage, in Volts.")
        .def_readwrite("current", &BmsBasicMessage::current,
                    "Current flowing from/to the battery, in Amperes. Positive for discharge, negative for charge.")
        .def_readwrite("temperature", &BmsBasicMessage::temperature,
                    "Average temperature of the battery pack, in Celsius.");

    // Bind the BmsExtendedMessage struct
    py::class_<BmsExtendedMessage>(m, "BmsExtendedMessage", "Represents extended status flags (alarms/warnings) from the BMS.")
        .def(py::init<>())
        .def_readwrite("alarm_status_1", &BmsExtendedMessage::alarm_status_1,
                    "First set of critical alarm flags (bitwise).")
        .def_readwrite("alarm_status_2", &BmsExtendedMessage::alarm_status_2,
                    "Second set of critical alarm flags (bitwise).")
        .def_readwrite("warn_status_1", &BmsExtendedMessage::warn_status_1,
                    "First set of non-critical warning flags (bitwise).")
        .def_readwrite("warn_status_2", &BmsExtendedMessage::warn_status_2,
                    "Second set of non-critical warning flags (bitwise).");

    // Expose the RcStateMessage struct
    py::class_<RcStateMessage>(m, "RcStateMessage")
        .def_readwrite("swa", &RcStateMessage::swa)
        .def_readwrite("swb", &RcStateMessage::swb)
        .def_readwrite("swc", &RcStateMessage::swc)
        .def_readwrite("swd", &RcStateMessage::swd)
        .def_readwrite("stick_right_v", &RcStateMessage::stick_right_v)
        .def_readwrite("stick_right_h", &RcStateMessage::stick_right_h)
        .def_readwrite("stick_left_v", &RcStateMessage::stick_left_v)
        .def_readwrite("stick_left_h", &RcStateMessage::stick_left_h)
        .def_readwrite("var_a", &RcStateMessage::var_a);

    // Expose the RangerCoreState struct
    py::class_<RangerCoreState>(m, "RangerCoreState")
        .def_readwrite("time_stamp", &RangerCoreState::time_stamp)
        .def_readwrite("system_state", &RangerCoreState::system_state)
        .def_readwrite("motion_state", &RangerCoreState::motion_state)
        .def_readwrite("light_state", &RangerCoreState::light_state)
        .def_readwrite("motion_mode_state", &RangerCoreState::motion_mode_state)
        .def_readwrite("rc_state", &RangerCoreState::rc_state)
        .def_readwrite("odometry", &RangerCoreState::odometry);

    // Expose the RangerActuatorState struct
    py::class_<RangerActuatorState>(m, "RangerActuatorState")
        .def_readwrite("time_stamp", &RangerActuatorState::time_stamp)
        .def_readwrite("motor_angles", &RangerActuatorState::motor_angles)
        .def_readwrite("motor_speeds", &RangerActuatorState::motor_speeds)
        .def_property("actuator_hs_state",
            [](RangerActuatorState &s) {
                return std::vector<ActuatorHSStateMessage>(
                    s.actuator_hs_state, s.actuator_hs_state + 8
                );
            },
            [](RangerActuatorState &s, const std::vector<ActuatorHSStateMessage> &v) {
                if(v.size() != 8) throw std::runtime_error("Expected vector of size 8");
                std::copy(v.begin(), v.end(), s.actuator_hs_state);
            }
        )
        .def_property("actuator_ls_state",
            [](RangerActuatorState &s) {
                return std::vector<ActuatorLSStateMessage>(
                    s.actuator_ls_state, s.actuator_ls_state + 8
                );
            },
            [](RangerActuatorState &s, const std::vector<ActuatorLSStateMessage> &v) {
                if(v.size() != 8) throw std::runtime_error("Expected vector of size 8");
                std::copy(v.begin(), v.end(), s.actuator_ls_state);
            }
        );
        // .def_readwrite("actuator_hs_state", &RangerActuatorState::actuator_hs_state)
        // .def_readwrite("actuator_ls_state", &RangerActuatorState::actuator_ls_state);

    // Expose the RangerCommonSensorState struct
    py::class_<RangerCommonSensorState>(m, "RangerCommonSensorState")
        .def_readwrite("time_stamp", &RangerCommonSensorState::time_stamp)
        .def_readwrite("bms_basic_state", &RangerCommonSensorState::bms_basic_state)
        .def_readwrite("bms_extended_state", &RangerCommonSensorState::bms_extended_state);

    // Expose the RangerRobot class
    py::class_<RangerRobot>(m, "RangerRobot")
        .def(py::init<RangerRobot::Variant>(), py::arg("variant")) // Constructor
        .def("connect", &RangerRobot::Connect, py::arg("can_name")) // Connect method
        .def("enable_commanded_mode", &RangerRobot::EnableCommandedMode) // EnableCommandedMode method
        .def("request_version", &RangerRobot::RequestVersion, py::arg("timeout_sec") = 3) // RequestVersion method
        .def("reset_robot_state", &RangerRobot::ResetRobotState) // ResetRobotState method
        .def("disable_light_control", &RangerRobot::DisableLightControl) // DisableLightControl method
        .def("get_parser_protocol_version", &RangerRobot::GetParserProtocolVersion) // GetParserProtocolVersion method
        .def("set_motion_mode", &RangerRobot::SetMotionMode, py::arg("mode")) // SetMotionMode method
        .def("set_motion_command", &RangerRobot::SetMotionCommand, 
             py::arg("linear_vel"), py::arg("steer_angle"), py::arg("angular_vel") = 0.0) // SetMotionCommand method
        .def("set_light_command", &RangerRobot::SetLightCommand, 
             py::arg("f_mode"), py::arg("f_value"), py::arg("r_mode"), py::arg("r_value")) // SetLightCommand method
        .def("get_robot_state", &RangerRobot::GetRobotState) // GetRobotState method
        .def("get_actuator_state", &RangerRobot::GetActuatorState) // GetActuatorState method
        .def("get_common_sensor_state", &RangerRobot::GetCommonSensorState); // GetCommonSensorState method
}