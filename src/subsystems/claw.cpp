#include "subsystems/claw.hpp"
#include "robot_config.hpp"

Claw::Claw(int port)
    : motor(port, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees),
      stall(CLAW_STALL_SPEED_RPM, CLAW_SPIN_UP_MS, CLAW_STALL_TIME_MS) {}

void Claw::init() {
	motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	motor.set_current_limit(CLAW_CURRENT_LIMIT_MA);
}

void Claw::open() {
	start(Motion::Opening, CLAW_OPEN_VOLTAGE);
}

void Claw::close() {
	start(Motion::Closing, CLAW_CLOSE_VOLTAGE);
}

void Claw::start(Motion next, int millivolts) {
	motion = next;
	motion_started_at = pros::millis();
	stall.start(motion_started_at);
	motor.move_voltage(millivolts);
}

void Claw::update() {
	if (motion == Motion::Idle) {
		return;
	}
	std::uint32_t now = pros::millis();
	bool timed_out = now - motion_started_at >= CLAW_TIMEOUT_MS;
	if (stall.update(motor.get_actual_velocity(), now) || timed_out) {
		finish();
	}
}

void Claw::finish() {
	if (motion == Motion::Closing) {
		motor.move_voltage(CLAW_GRIP_VOLTAGE);
	} else {
		motor.brake();
	}
	motion = Motion::Idle;
}

double Claw::temperature() const {
	return motor.get_temperature();
}

void Claw::driver(pros::Controller& controller) {
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
		open();
	}
	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
		close();
	}
	update();
}
