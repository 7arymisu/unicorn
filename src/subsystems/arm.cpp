#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

// Move arm to target angle
void armToAngle(double target, int speed) {
	motorArm.spinToPosition(target, degrees, speed, velocityUnits::pct, false);
}

void updateArm() {
	static bool wasManual = false;
	bool l1 = Controller1.ButtonL1.pressing();
	bool l2 = Controller1.ButtonL2.pressing();

	if (l1 || l2)         motorArm.spin(l1 ? forward : reverse, ARM_SPEED_PCT, percent);
	else if (wasManual)   motorArm.stop();
	else if (Controller1.ButtonA.pressing())    armToAngle(ARM_PICKUP, ARM_FAST_PCT);
	else if (Controller1.ButtonB.pressing())    armToAngle(ARM_BACK, ARM_FAST_PCT);
	else if (Controller1.ButtonUp.pressing())   armToAngle(ARM_TOP, ARM_FAST_PCT);
	else if (Controller1.ButtonDown.pressing()) armToAngle(ARM_BOTTOM, ARM_FAST_PCT);

	wasManual = l1 || l2;
}

void printArmPosition() {
	Brain.Screen.setCursor(1, 1);
	Brain.Screen.print("Arm: %.0f      ", motorArm.position(degrees));
}