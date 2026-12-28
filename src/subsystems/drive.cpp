#include <stdlib.h>
#include "subsystems/drive.h"
#include "robot-config.h"

using namespace vex;

static const int DRIVE_DEADBAND = 5;

static int clampPct(int v) {
	if (v > 100) return 100;
	if (v < -100) return -100;
	return v;
}

// Teleop arcade drive
void updateDrive() {
	int fwd   = Controller1.Axis3.position();
	int turn  = Controller1.Axis1.position();
	int left  = clampPct(fwd + turn);
	int right = clampPct(fwd - turn);

	if (abs(left) < DRIVE_DEADBAND && abs(right) < DRIVE_DEADBAND) {
		LeftDriveSmart.stop();
		RightDriveSmart.stop();
	} else {
		LeftDriveSmart.spin(forward, left, percent);
		RightDriveSmart.spin(forward, right, percent);
	}
}
