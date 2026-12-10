#include "subsystems/drivetrain.hpp"
#include "control_math.hpp"
#include "robot_config.hpp"

Drivetrain::Drivetrain(std::initializer_list<std::int8_t> left_ports,
                       std::initializer_list<std::int8_t> right_ports)
    : left(left_ports), right(right_ports) {}

void Drivetrain::init() {
	left.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
	right.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
}

void Drivetrain::arcade(int forward, int turn) {
	control::DrivePower power = control::arcade(forward, turn, CONTROLLER_MAX_INPUT);
	left.move(power.left);
	right.move(power.right);
}

void Drivetrain::driver(pros::Controller& controller) {
	int forward = control::apply_deadband(controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y), CONTROLLER_DEADBAND);
	int turn = control::apply_deadband(controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X), CONTROLLER_DEADBAND);
	arcade(forward, turn);
}
