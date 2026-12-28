#include <math.h>
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const double ARM_TOLERANCE          = 5;
static const int    ARM_MOVE_TIMEOUT_MS    = 3000;
static const int    ARM_STALL_GRACE_MS     = 300;
static const int    ARM_STALL_VELOCITY_PCT = 3;

static bool armStalled(timer &t) {
	return t.time(msec) > ARM_STALL_GRACE_MS &&
		fabs(motorArm.velocity(percent)) < ARM_STALL_VELOCITY_PCT;
}

// Moves the arm to a target angle, giving up on a stall or timeout
void armToAngle(double target, int speed) {
	timer t;
	bool goingUp = motorArm.position(degrees) < target;
	motorArm.spin(goingUp ? forward : reverse, speed, percent);

	while (t.time(msec) < ARM_MOVE_TIMEOUT_MS && !armStalled(t)) {
		double pos = motorArm.position(degrees);
		double remaining = goingUp ? target - pos : pos - target;
		if (remaining <= ARM_TOLERANCE) break;
		wait(10, msec);
	}
	motorArm.stop();
}

void updateArm() {
	if      (Controller1.ButtonA.pressing())    armToAngle(ARM_PICKUP, ARM_FAST_PCT);
	else if (Controller1.ButtonB.pressing())    armToAngle(ARM_BACK, ARM_FAST_PCT);
	else if (Controller1.ButtonUp.pressing())   armToAngle(ARM_TOP);
	else if (Controller1.ButtonDown.pressing()) armToAngle(ARM_BOTTOM);
	else if (Controller1.ButtonL1.pressing())   motorArm.spin(forward, ARM_SPEED_PCT, percent);
	else if (Controller1.ButtonL2.pressing())   motorArm.spin(reverse, ARM_SPEED_PCT, percent);
	else                                        motorArm.stop();
}

void printArmPosition() {
	Brain.Screen.setCursor(1, 1);
	Brain.Screen.print("Arm: %.0f      ", motorArm.position(degrees));
}
