#pragma once

#include "api.h"

class Claw {
  public:
	Claw(int port);

	void init();
	void open();
	void close();
	void driver(pros::Controller& controller);

  private:
	pros::Motor motor;
	bool moving = false;
	std::uint32_t move_start = 0;

	void move_to(double degrees);
};
