#include "subsystems/dr4b.hpp"
#include "robot_config.hpp"
#include <algorithm>

Dr4b::Dr4b(int left_port, int right_port)
    : arm({static_cast<std::int8_t>(left_port), static_cast<std::int8_t>(right_port)},
          pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees),
      zero_stall(DR4B_STALL_SPEED_RPM, DR4B_ZERO_SPIN_UP_MS, DR4B_STALL_TIME_MS) {}

void Dr4b::init() {
	arm.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
	arm.set_current_limit_all(DR4B_CURRENT_LIMIT_MA);
}

void Dr4b::start_zeroing() {
	if (state != State::Unzeroed) {
		return;
	}
	state = State::Zeroing;
	manual = false;
	zero_started_at = pros::millis();
	zero_stall.start(zero_started_at);
	arm.move_voltage(-DR4B_ZERO_VOLTAGE);
}

void Dr4b::update() {
	if (state != State::Zeroing) {
		return;
	}
	std::uint32_t now = pros::millis();
	if (zero_stall.update(fastest_speed(), now)) {
		finish_zeroing(true);
	} else if (now - zero_started_at >= DR4B_ZERO_TIMEOUT_MS) {
		finish_zeroing(false);
	}
}

void Dr4b::finish_zeroing(bool stalled) {
	arm.brake();
	if (stalled) {
		arm.tare_position_all();
		state = State::Ready;
	} else {
		state = State::Unzeroed;
	}
}

bool Dr4b::is_zeroed() const {
	return state == State::Ready;
}

bool Dr4b::is_zeroing() const {
	return state == State::Zeroing;
}

void Dr4b::go_to(double degrees) {
	if (!is_zeroed()) {
		return;
	}
	manual = false;
	arm.move_absolute(control::clamp_position(degrees, DR4B_MIN_POSITION, DR4B_MAX_POSITION),
	                  DR4B_PRESET_SPEED);
}

void Dr4b::move_manual(int power) {
	if (is_zeroing()) {
		return;
	}
	manual = true;
	int limited = is_zeroed()
	                  ? control::limit_to_range(power, position(), DR4B_MIN_POSITION, DR4B_MAX_POSITION)
	                  : control::clamp_power(power, DR4B_UNZEROED_MAX_POWER);
	if (limited == 0) {
		arm.brake();
	} else {
		arm.move(limited);
	}
}

void Dr4b::push_down(int millivolts) {
	if (is_zeroing()) {
		return;
	}
	manual = false;
	arm.move_voltage(-millivolts);
}

void Dr4b::hold() {
	manual = false;
	arm.brake();
}

double Dr4b::position() const {
	return arm.get_position();
}

double Dr4b::fastest_speed() const {
	double fastest = 0;
	for (double speed : arm.get_actual_velocity_all()) {
		fastest = std::max(fastest, control::absolute(speed));
	}
	return fastest;
}

double Dr4b::hottest_temperature() const {
	double hottest = 0;
	for (double temperature : arm.get_temperature_all()) {
		hottest = std::max(hottest, temperature);
	}
	return hottest;
}

void Dr4b::driver(pros::Controller& controller) {
	update();

	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
		move_manual(CONTROLLER_MAX_INPUT);
	} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
		move_manual(-CONTROLLER_MAX_INPUT);
	} else if (manual) {
		hold();
	}

	if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
		go_to(DR4B_MATCH_LOAD);
	}
}
