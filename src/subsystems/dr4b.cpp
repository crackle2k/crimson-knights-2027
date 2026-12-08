#include "subsystems/dr4b.hpp"
#include "constants.h"

Dr4b::Dr4b(int left_port, int right_port)
    : arm({(std::int8_t)left_port, (std::int8_t)right_port}, pros::v5::MotorGears::green,
          pros::v5::MotorUnits::degrees) {}

void Dr4b::init() {
	arm.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
}

void Dr4b::zero(pros::Controller& controller) {
	arm.move_voltage(-DR4B_ZERO_VOLTAGE);
	pros::delay(300);

	std::uint32_t start = pros::millis();
	while (arm.get_current_draw() < DR4B_ZERO_CURRENT && pros::millis() - start < DR4B_ZERO_TIMEOUT) {
		pros::delay(10);
	}

	arm.tare_position_all();
	arm.brake();
	controller.rumble(".");
}

void Dr4b::go_to(double degrees) {
	manual = false;
	arm.move_absolute(degrees, DR4B_PRESET_SPEED);
}

void Dr4b::place(Claw& claw) {
	manual = false;
	arm.move_voltage(-DR4B_PLACE_VOLTAGE);
	pros::delay(DR4B_PLACE_TIME);
	claw.open();
	arm.brake();
}

void Dr4b::driver(pros::Controller& controller, Claw& claw) {
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
		arm.move(127);
		manual = true;
	} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
		arm.move(-127);
		manual = true;
	} else if (manual) {
		arm.brake();
		manual = false;
	}

	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
		go_to(DR4B_MATCH_LOAD);
	}
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
		place(claw);
	}
}
