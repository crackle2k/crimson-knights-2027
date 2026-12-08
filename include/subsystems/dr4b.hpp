#pragma once

#include "api.h"
#include "subsystems/claw.hpp"

class Dr4b {
  public:
	Dr4b(int left_port, int right_port);

	void init();
	void zero(pros::Controller& controller);
	void go_to(double degrees);
	void place(Claw& claw);
	void driver(pros::Controller& controller, Claw& claw);

  private:
	pros::MotorGroup arm;
	bool manual = false;
};
