#pragma once

namespace control {

constexpr int absolute(int value) {
	return value < 0 ? -value : value;
}

constexpr int apply_deadband(int input, int deadband) {
	return absolute(input) < deadband ? 0 : input;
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

}
