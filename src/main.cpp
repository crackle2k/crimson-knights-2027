#include "main.h"
#include "constants.h"
#include "subsystems/claw.hpp"
#include "subsystems/dr4b.hpp"

pros::MotorGroup left_drive({DRIVETRAIN_LEFT_MOTOR_1, DRIVETRAIN_LEFT_MOTOR_2});
pros::MotorGroup right_drive({DRIVETRAIN_RIGHT_MOTOR_1, DRIVETRAIN_RIGHT_MOTOR_2});

pros::Controller controller(pros::E_CONTROLLER_MASTER);

Dr4b dr4b(DR4B_LEFT_MOTOR, DR4B_RIGHT_MOTOR);
Claw claw(CLAW_MOTOR);

void initialize() {
	pros::lcd::initialize();
	dr4b.init();
	claw.init();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {
	left_drive.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
	right_drive.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);

	dr4b.zero(controller);

	while (true) {
		int direction = controller.get_analog(ANALOG_LEFT_Y);
		int turn = controller.get_analog(ANALOG_RIGHT_X);

		left_drive.move(direction + turn);
		right_drive.move(direction - turn);

		dr4b.driver(controller, claw);
		claw.driver(controller);

		pros::delay(20);
	}
}

// guta was here
