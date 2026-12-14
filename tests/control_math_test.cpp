#include "control_math.hpp"

static_assert(control::apply_deadband(3, 5) == 0);
static_assert(control::apply_deadband(-4, 5) == 0);
static_assert(control::apply_deadband(5, 5) == 5);
static_assert(control::apply_deadband(-90, 5) == -90);

static_assert(control::arcade(100, 0, 127).left == 100);
static_assert(control::arcade(100, 0, 127).right == 100);
static_assert(control::arcade(127, 127, 127).left == 127);
static_assert(control::arcade(127, 127, 127).right == 0);
static_assert(control::arcade(100, 50, 127).left == 127);
static_assert(control::arcade(100, 50, 127).right == 42);
static_assert(control::arcade(-127, 0, 127).left == -127);

int main() {
	return 0;
}
