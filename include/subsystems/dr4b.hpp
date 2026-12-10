#pragma once

#include "api.h"

class Dr4b {
  public:
	Dr4b(int left_port, int right_port);

	void init();
	void go_to(double degrees);
	void move_manual(int power);
	void push_down(int millivolts);
	void hold();

	double position() const;
	double hottest_temperature() const;
	void driver(pros::Controller& controller);

  private:
	pros::MotorGroup arm;
	bool manual = false;
};
