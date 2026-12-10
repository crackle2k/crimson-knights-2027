#include "main.h"
#include "robot_config.hpp"
#include "subsystems/claw.hpp"
#include "subsystems/dr4b.hpp"
#include "subsystems/drivetrain.hpp"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

Drivetrain drivetrain({DRIVETRAIN_LEFT_MOTOR_1, DRIVETRAIN_LEFT_MOTOR_2},
                      {DRIVETRAIN_RIGHT_MOTOR_1, DRIVETRAIN_RIGHT_MOTOR_2});
Dr4b dr4b(DR4B_LEFT_MOTOR, DR4B_RIGHT_MOTOR);
Claw claw(CLAW_MOTOR);

bool placing = false;
std::uint32_t place_started_at = 0;

void initialize() {
	pros::lcd::initialize();
	drivetrain.init();
	dr4b.init();
	claw.init();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void update_place() {
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
		dr4b.push_down(DR4B_PLACE_VOLTAGE);
		placing = true;
		place_started_at = pros::millis();
	}
	if (placing && pros::millis() - place_started_at >= DR4B_PLACE_TIME_MS) {
		claw.open();
		dr4b.hold();
		placing = false;
	}
}

void show_status() {
	pros::lcd::print(0, "Lift position: %.0f", dr4b.position());
	pros::lcd::print(1, "Lift temp: %.0f C", dr4b.hottest_temperature());
	pros::lcd::print(2, "Claw temp: %.0f C", claw.temperature());
}

void opcontrol() {
	while (true) {
		drivetrain.driver(controller);
		dr4b.driver(controller);
		claw.driver(controller);
		update_place();
		show_status();
		pros::delay(LOOP_DELAY_MS);
	}
}
