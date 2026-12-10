#pragma once

#include "api.h"
#include "control_math.hpp"

class Dr4b {
  public:
	Dr4b(int left_port, int right_port);

	void init();
	void start_zeroing();
	void update();
	bool is_zeroed() const;
	bool is_zeroing() const;

	void go_to(double degrees);
	void move_manual(int power);
	void push_down(int millivolts);
	void hold();

	double position() const;
	double hottest_temperature() const;
	void driver(pros::Controller& controller);

  private:
	enum class State { Unzeroed, Zeroing, Ready };

	pros::MotorGroup arm;
	State state = State::Unzeroed;
	bool manual = false;
	std::uint32_t zero_started_at = 0;
	control::StallDetector zero_stall;

	double fastest_speed() const;
	void finish_zeroing(bool stalled);
};
