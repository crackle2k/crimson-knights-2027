# State

- Subsystems: `Drivetrain`, `Dr4b`, `Claw` in `src/subsystems/`; all ports and tuning in `include/robot_config.hpp`; pure math in `include/control_math.hpp`.
- Test: `arm-none-eabi-g++ -std=gnu++20 -fsyntax-only -Iinclude tests/control_math_test.cpp` (static_asserts run at compile time; no host g++ on this PC).
- Controls: left stick Y drive, right stick X turn, R2 lift up, L2 lift down, A claw toggle.
- Lift range 0 to 600 motor degrees. 0 = wherever it rests when the program starts, so always start fully down.
- Lift direction check: R2 must raise the lift and "Lift position" must go up. If not, flip the signs of DR4B_LEFT_MOTOR and DR4B_RIGHT_MOTOR.
- Claw is a piston on ADI port A (assumed). Starts retracted (assumed open); swap open/close in `claw.cpp` if reversed.
- Auton is empty. Not tested on hardware yet. Upload on blocks: `pros mu`.
