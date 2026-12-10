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

constexpr int DR4B_ZERO_VOLTAGE = 6000;
constexpr std::uint32_t DR4B_ZERO_TIMEOUT_MS = 3000;
constexpr std::uint32_t DR4B_ZERO_SPIN_UP_MS = 300;
constexpr std::uint32_t DR4B_STALL_TIME_MS = 150;
constexpr double DR4B_STALL_SPEED_RPM = 5;

constexpr double DR4B_MIN_POSITION = 0;
constexpr double DR4B_MAX_POSITION = 1000;
constexpr int DR4B_UNZEROED_MAX_POWER = 50;
constexpr int DR4B_CURRENT_LIMIT_MA = 2500;

constexpr double DR4B_MATCH_LOAD = 30;
constexpr int DR4B_PRESET_SPEED = 200;

constexpr int DR4B_PLACE_VOLTAGE = 8000;
constexpr std::uint32_t DR4B_PLACE_TIME_MS = 200;

constexpr int CLAW_MOTOR = 8;
constexpr int CLAW_OPEN_VOLTAGE = -6000;
constexpr int CLAW_CLOSE_VOLTAGE = 6000;
constexpr int CLAW_GRIP_VOLTAGE = 2500;
constexpr int CLAW_CURRENT_LIMIT_MA = 750;
constexpr std::uint32_t CLAW_TIMEOUT_MS = 2000;
constexpr std::uint32_t CLAW_SPIN_UP_MS = 100;
constexpr std::uint32_t CLAW_STALL_TIME_MS = 100;
constexpr double CLAW_STALL_SPEED_RPM = 5;
