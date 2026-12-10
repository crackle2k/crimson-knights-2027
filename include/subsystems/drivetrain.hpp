#pragma once

#include "api.h"

class Drivetrain {
  public:
	Drivetrain(std::initializer_list<std::int8_t> left_ports, std::initializer_list<std::int8_t> right_ports);

	void init();
	void arcade(int forward, int turn);
	void driver(pros::Controller& controller);

  private:
	pros::MotorGroup left;
	pros::MotorGroup right;
};
