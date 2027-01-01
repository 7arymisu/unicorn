#include <stdlib.h>
#include "subsystems/drive.h"
#include "robot-config.h"

using namespace vex;

static const int DRIVE_DEADBAND = 5;
static const int ACCEL_STEP     = 8;
static const int DECEL_STEP     = 12;

static int clampPct(int v) {
	if (v > 100) return 100;
	if (v < -100) return -100;
	return v;
}

// Slew rate limiter
static int slew(int current, int target) {
	bool isAccelerating = abs(target) > abs(current) && current * target >= 0;
	int step = isAccelerating ? ACCEL_STEP : DECEL_STEP;

	if (target > current + step) return current + step;
	if (target < current - step) return current - step;
	return target;
}

// Set motor speed
static void setSide(motor &side, int speed) {
	if (speed == 0) {
		side.stop();
	} else {
		side.spin(forward, speed, percent);
	}
}

// Arcade drive
void updateDrive() {
	static int outputLeft = 0;
	static int outputRight = 0;

	int fwd   = Controller1.Axis3.position();
	int turn  = Controller1.Axis1.position();
	int left  = clampPct(fwd + turn);
	int right = clampPct(fwd - turn);

	if (abs(left) < DRIVE_DEADBAND && abs(right) < DRIVE_DEADBAND) {
		left = 0;
		right = 0;
	}

	outputLeft  = slew(outputLeft, left);
	outputRight = slew(outputRight, right);

	setSide(LeftDriveSmart, outputLeft);
	setSide(RightDriveSmart, outputRight);
}