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

void zero_lift_blocking() {
	dr4b.start_zeroing();
	while (dr4b.is_zeroing()) {
		dr4b.update();
		pros::delay(LOOP_DELAY_MS);
	}
}

void autonomous() {
	zero_lift_blocking();
}

void update_place() {
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A) && dr4b.is_zeroed()) {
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

const char* lift_status() {
	if (dr4b.is_zeroed()) {
		return "zeroed";
	}
	return dr4b.is_zeroing() ? "zeroing" : "NOT ZEROED";
}

void show_status() {
	pros::lcd::print(0, "Lift: %s", lift_status());
	pros::lcd::print(1, "Lift temp: %.0f C", dr4b.hottest_temperature());
	pros::lcd::print(2, "Claw temp: %.0f C", claw.temperature());
}

void opcontrol() {
	bool was_zeroing = dr4b.is_zeroing();
	dr4b.start_zeroing();

	while (true) {
		drivetrain.driver(controller);
		dr4b.driver(controller);
		claw.driver(controller);
		update_place();
		show_status();

		if (was_zeroing && !dr4b.is_zeroing()) {
			controller.rumble(dr4b.is_zeroed() ? "." : "---");
		}
		was_zeroing = dr4b.is_zeroing();

		pros::delay(LOOP_DELAY_MS);
	}
}
