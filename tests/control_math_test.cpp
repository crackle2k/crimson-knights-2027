#include "control_math.hpp"

using control::StallDetector;

static_assert(control::apply_deadband(3, 5) == 0);
static_assert(control::apply_deadband(-4, 5) == 0);
static_assert(control::apply_deadband(5, 5) == 5);
static_assert(control::apply_deadband(-90, 5) == -90);

static_assert(control::clamp_power(127, 50) == 50);
static_assert(control::clamp_power(-127, 50) == -50);
static_assert(control::clamp_power(20, 50) == 20);

static_assert(control::clamp_position(-10, 0, 600) == 0);
static_assert(control::clamp_position(700, 0, 600) == 600);
static_assert(control::clamp_position(30, 0, 600) == 30);

static_assert(control::limit_to_range(127, 600, 0, 600) == 0);
static_assert(control::limit_to_range(-127, 600, 0, 600) == -127);
static_assert(control::limit_to_range(-127, 0, 0, 600) == 0);
static_assert(control::limit_to_range(127, 0, 0, 600) == 127);
static_assert(control::limit_to_range(127, 300, 0, 600) == 127);

static_assert(control::arcade(100, 0, 127).left == 100);
static_assert(control::arcade(100, 0, 127).right == 100);
static_assert(control::arcade(127, 127, 127).left == 127);
static_assert(control::arcade(127, 127, 127).right == 0);
static_assert(control::arcade(100, 50, 127).left == 127);
static_assert(control::arcade(100, 50, 127).right == 42);
static_assert(control::arcade(-127, 0, 127).left == -127);

constexpr bool stalled_after(double speed, std::uint32_t run_ms) {
	StallDetector detector(5, 300, 150);
	detector.start(1000);
	bool stalled = false;
	for (std::uint32_t now = 1000; now <= 1000 + run_ms; now += 10) {
		stalled = detector.update(speed, now);
	}
	return stalled;
}

static_assert(!stalled_after(0, 290));
static_assert(!stalled_after(0, 440));
static_assert(stalled_after(0, 450));
static_assert(!stalled_after(80, 2000));
static_assert(!stalled_after(-80, 2000));

constexpr bool movement_resets_stall_timer() {
	StallDetector detector(5, 0, 150);
	detector.start(0);
	detector.update(0, 0);
	detector.update(0, 100);
	detector.update(60, 120);
	return !detector.update(0, 200) && detector.update(0, 270);
}

static_assert(movement_resets_stall_timer());

int main() {
	return 0;
}
