#pragma once

#include "api.h"

class Claw {
  public:
	explicit Claw(char adi_port);

	void open();
	void close();
	void driver(pros::Controller& controller);

  private:
	pros::adi::Pneumatics piston;
};
