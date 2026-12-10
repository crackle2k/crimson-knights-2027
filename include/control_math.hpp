#pragma once

#include <cstdint>

namespace control {

constexpr int absolute(int value) {
	return value < 0 ? -value : value;
}

constexpr double absolute(double value) {
	return value < 0 ? -value : value;
}

constexpr int apply_deadband(int input, int deadband) {
	return absolute(input) < deadband ? 0 : input;
}

constexpr int clamp_power(int input, int max_power) {
	if (input > max_power) {
		return max_power;
	}
	if (input < -max_power) {
		return -max_power;
	}
	return input;
}

constexpr double clamp_position(double target, double min_position, double max_position) {
	if (target < min_position) {
		return min_position;
	}
	if (target > max_position) {
		return max_position;
	}
	return target;
}

constexpr int limit_to_range(int input, double position, double min_position, double max_position) {
	if (input > 0 && position >= max_position) {
		return 0;
	}
	if (input < 0 && position <= min_position) {
		return 0;
	}
	return input;
}

struct DrivePower {
	int left;
	int right;
};

constexpr DrivePower arcade(int forward, int turn, int max_power) {
	int left = forward + turn;
	int right = forward - turn;
	int largest = absolute(left) > absolute(right) ? absolute(left) : absolute(right);
	if (largest > max_power) {
		left = left * max_power / largest;
		right = right * max_power / largest;
	}
	return {left, right};
}

class StallDetector {
  public:
	constexpr StallDetector(double max_stalled_speed, std::uint32_t spin_up_ms, std::uint32_t stall_ms)
	    : max_stalled_speed(max_stalled_speed), spin_up_ms(spin_up_ms), stall_ms(stall_ms) {}

	constexpr void start(std::uint32_t now_ms) {
		started_at = now_ms;
		slow_since = now_ms;
	}

	constexpr bool update(double speed, std::uint32_t now_ms) {
		if (now_ms - started_at < spin_up_ms) {
			slow_since = started_at + spin_up_ms;
			return false;
		}
		if (absolute(speed) > max_stalled_speed) {
			slow_since = now_ms;
			return false;
		}
		return now_ms - slow_since >= stall_ms;
	}

  private:
	double max_stalled_speed;
	std::uint32_t spin_up_ms;
	std::uint32_t stall_ms;
	std::uint32_t started_at = 0;
	std::uint32_t slow_since = 0;
};

}
