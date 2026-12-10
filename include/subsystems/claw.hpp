#pragma once

#include "api.h"
#include "control_math.hpp"

class Claw {
  public:
	explicit Claw(int port);

	void init();
	void open();
	void close();
	void update();
	double temperature() const;
	void driver(pros::Controller& controller);

  private:
	enum class Motion { Idle, Opening, Closing };

	pros::Motor motor;
	Motion motion = Motion::Idle;
	std::uint32_t motion_started_at = 0;
	control::StallDetector stall;

	void start(Motion next, int millivolts);
	void finish();
};
