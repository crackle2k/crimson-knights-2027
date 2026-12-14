#include "main.h"
#include "robot_config.hpp"
#include "subsystems/claw.hpp"
#include "subsystems/dr4b.hpp"
#include "subsystems/drivetrain.hpp"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

Drivetrain drivetrain({DRIVETRAIN_LEFT_MOTOR_1, DRIVETRAIN_LEFT_MOTOR_2},
                      {DRIVETRAIN_RIGHT_MOTOR_1, DRIVETRAIN_RIGHT_MOTOR_2});
Dr4b dr4b(DR4B_LEFT_MOTOR, DR4B_RIGHT_MOTOR);
Claw claw(CLAW_PISTON_PORT);

void initialize() {
	pros::lcd::initialize();
	drivetrain.init();
	dr4b.init();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void show_status() {
	pros::lcd::print(0, "Lift position: %.0f", dr4b.position());
	pros::lcd::print(1, "Lift temp: %.0f C", dr4b.hottest_temperature());
}

void opcontrol() {
	while (true) {
		drivetrain.driver(controller);
		dr4b.driver(controller);
		claw.driver(controller);
		show_status();
		pros::delay(LOOP_DELAY_MS);
	}
}
