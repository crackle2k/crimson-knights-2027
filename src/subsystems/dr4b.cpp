#include "subsystems/dr4b.hpp"
#include "robot_config.hpp"
#include <algorithm>

Dr4b::Dr4b(int left_port, int right_port)
    : arm({static_cast<std::int8_t>(left_port), static_cast<std::int8_t>(right_port)},
          pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees) {}

void Dr4b::init() {
	arm.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	arm.set_current_limit_all(DR4B_CURRENT_LIMIT_MA);
	arm.tare_position_all();
}

void Dr4b::move_to(double degrees) {
	moving = true;
	arm.move_absolute(std::clamp(degrees, DR4B_MIN_POSITION, DR4B_MAX_POSITION), DR4B_SPEED_RPM);
}

void Dr4b::hold() {
	moving = false;
	arm.brake();
}

double Dr4b::position() const {
	return arm.get_position();
}

double Dr4b::hottest_temperature() const {
	double hottest = 0;
	for (double temperature : arm.get_temperature_all()) {
		hottest = std::max(hottest, temperature);
	}
	return hottest;
}

void Dr4b::driver(pros::Controller& controller) {
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
		move_to(DR4B_MAX_POSITION);
	} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
		move_to(DR4B_MIN_POSITION);
	} else if (moving) {
		hold();
	}
}
