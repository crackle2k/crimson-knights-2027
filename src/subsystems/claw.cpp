#include "subsystems/claw.hpp"
#include "constants.h"

Claw::Claw(int port) : motor(port, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees) {}

void Claw::init() {
	motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	motor.set_current_limit(CLAW_CURRENT_LIMIT);
	motor.tare_position();
}

void Claw::move_to(double degrees) {
	motor.move_absolute(degrees, CLAW_SPEED);
	moving = true;
	move_start = pros::millis();
}

void Claw::open() {
	move_to(CLAW_OPEN);
}

void Claw::close() {
	move_to(CLAW_CLOSED);
}

void Claw::driver(pros::Controller& controller) {
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
		open();
	}
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
		close();
	}

	if (moving && pros::millis() - move_start > CLAW_TIMEOUT) {
		motor.brake();
		moving = false;
	}
}
