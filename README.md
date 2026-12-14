# 11702 Crimson Knights

## Controls

| Control | Action |
|---|---|
| Left stick up / down | Drive forward / back |
| Right stick left / right | Turn |
| Hold R2 | Lift up |
| Hold L2 | Lift down |
| A | Claw open / close |

L1, R1 and the other buttons do nothing.

## Before you drive

1. Start with the lift fully down. Wherever it is when the program starts counts as 0.
2. Hold R2. The lift should go up and "Lift position" on the brain screen should rise. It stops at 600.
3. The claw starts open. Press A to close it.

Ports and limits are in `include/constants.hpp`.

## Ports

| Part | Port |
|---|---|
| Left drive motor 1 | 4 |
| Left drive motor 2 | 10 |
| Right drive motor 1 | 5 |
| Right drive motor 2 | 20 |
| Left lift motor | 11 |
| Right lift motor | 12 |
| Claw piston solenoid | A (3-wire port) |

Numbers 1 to 21 are Smart Ports. Letters are 3-wire ports.
