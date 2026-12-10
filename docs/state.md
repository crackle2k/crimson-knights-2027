# State

- Subsystems: `Drivetrain`, `Dr4b`, `Claw` in `src/subsystems/`; all ports and tuning in `include/robot_config.hpp`; pure math in `include/control_math.hpp`.
- Test: `arm-none-eabi-g++ -std=gnu++20 -fsyntax-only -Iinclude tests/control_math_test.cpp` (static_asserts run at compile time; no host g++ on this PC).
- Lift zeroes without blocking at the start of driver control (and blocking at the start of auton). Stall = both motors under 5 rpm for 150 ms after a 300 ms spin-up. Timeout 3 s leaves it unzeroed and rumbles `---`.
- Unzeroed lift: manual only, capped at power 50, no soft limits, presets and place disabled.
- MEASURE: `DR4B_MAX_POSITION` is a generous placeholder (1000 motor degrees). Raise the lift to its real top, read the position, set it a little below.
- Claw no longer uses angles: open/close drive until stall or 2 s; close then holds 2.5 V grip; open goes to the mechanical open stop. Add a position limit if fully open hits something.
- Lift current limit is 2500 mA (V5 max). Lower it only if the lift overheats; temps show on the brain screen.
- Auton only zeroes the lift. Claw `open()`/`close()` in auton need `claw.update()` called in a loop.
- Not tested on hardware yet. Upload when the robot is on blocks: `pros mu`.
