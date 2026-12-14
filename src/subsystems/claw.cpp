#include "subsystems/claw.hpp"

Claw::Claw(char adi_port) : piston(adi_port, false) {}

void Claw::open() {
	piston.retract();
}

void Claw::close() {
	piston.extend();
}

void Claw::driver(pros::Controller& controller) {
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
		piston.toggle();
	}
}
