#pragma once

#include <cstdint>

constexpr int CONTROLLER_MAX_INPUT = 127;
constexpr int CONTROLLER_DEADBAND = 5;
constexpr std::uint32_t LOOP_DELAY_MS = 20;

constexpr int DRIVETRAIN_LEFT_MOTOR_1 = -4;
constexpr int DRIVETRAIN_LEFT_MOTOR_2 = -10;
constexpr int DRIVETRAIN_RIGHT_MOTOR_1 = 5;
constexpr int DRIVETRAIN_RIGHT_MOTOR_2 = 20;

constexpr int DR4B_LEFT_MOTOR = 11;
constexpr int DR4B_RIGHT_MOTOR = -12;

constexpr double DR4B_MIN_POSITION = 0;
constexpr double DR4B_MAX_POSITION = 600;
constexpr int DR4B_SPEED_RPM = 200;
constexpr int DR4B_CURRENT_LIMIT_MA = 2500;

constexpr char CLAW_PISTON_PORT = 'A';
