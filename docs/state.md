# State

- Subsystems: `Drivetrain`, `Dr4b`, `Claw` in `src/subsystems/`; all ports and tuning in `include/robot_config.hpp`; pure math in `include/control_math.hpp`.
- Test: `arm-none-eabi-g++ -std=gnu++20 -fsyntax-only -Iinclude tests/control_math_test.cpp` (static_asserts run at compile time; no host g++ on this PC).
- Lift position 0 = wherever the lift rests when the program starts. Always start with the lift fully down, never from the top.
- Lift direction check: R1 must raise the lift and make "Lift position" on the brain go up. If not, flip the signs of DR4B_LEFT_MOTOR and DR4B_RIGHT_MOTOR; otherwise the soft limits block the buttons.
- MEASURE: `DR4B_MAX_POSITION` is a generous placeholder (1000 motor degrees). Raise the lift to its real top, read the position, set it a little below.
- Claw no longer uses angles: open/close drive until stall or 2 s; close then holds 2.5 V grip; open goes to the mechanical open stop. Add a position limit if fully open hits something.
- Lift current limit is 2500 mA (V5 max). Lower it only if the lift overheats; temps show on the brain screen.
- Auton only zeroes the lift. Claw `open()`/`close()` in auton need `claw.update()` called in a loop.
- Not tested on hardware yet. Upload when the robot is on blocks: `pros mu`.
