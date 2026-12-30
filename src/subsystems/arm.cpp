#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const int ARM_TIMEOUT_MS         = 1000;
static const int ARM_STALL_GRACE_MS     = 500;
static const int ARM_STALL_VELOCITY     = 3;

static timer armTimer;
static bool isRunning = false;

static void resetArmTimer() {
	armTimer.clear();
	isRunning = true;
}

static void stopArm() {
    motorArm.stop();
    isRunning = false;
}

bool isStalling() {
    bool stuck = armTimer.time(msec) > ARM_STALL_GRACE_MS &&
        fabs(motorArm.velocity(percent)) < ARM_STALL_VELOCITY;

    return stuck || armTimer.time(msec) > ARM_TIMEOUT_MS;
}

// Move arm to target angle
void armToAngle(double target, int speed) {
	resetArmTimer();
	motorArm.spinToPosition(target, degrees, speed, velocityUnits::pct, false);
}

static void manualUp() {
	resetArmTimer();
	motorArm.spin(forward, ARM_SPEED_PCT, percent);
}

static void manualDown() {
	resetArmTimer();
	motorArm.spin(reverse, ARM_SPEED_PCT, percent);
}

static void pickup() {
	armToAngle(ARM_PICKUP);
}

static void back() {
	armToAngle(ARM_BACK);
}

static void top() {
	armToAngle(ARM_TOP);
}

static void bottom() {
	armToAngle(ARM_BOTTOM);
}

void setupArmControls() {
    Controller1.ButtonL1.pressed(manualUp);
    Controller1.ButtonL1.released(stopArm);
    Controller1.ButtonL2.pressed(manualDown);
    Controller1.ButtonL2.released(stopArm);

    Controller1.ButtonA.pressed(pickup);
    Controller1.ButtonB.pressed(back);
    Controller1.ButtonUp.pressed(top);
    Controller1.ButtonDown.pressed(bottom);
}

void updateArm() {
	static bool wasManual = false;
	bool l1 = Controller1.ButtonL1.pressing();
	bool l2 = Controller1.ButtonL2.pressing();

	if (l1 || l2)         motorArm.spin(l1 ? forward : reverse, ARM_SPEED_PCT, percent);
	else if (wasManual)   motorArm.stop();
	else if (Controller1.ButtonA.pressing())    armToAngle(ARM_PICKUP);
	else if (Controller1.ButtonB.pressing())    armToAngle(ARM_BACK);
	else if (Controller1.ButtonUp.pressing())   armToAngle(ARM_TOP);
	else if (Controller1.ButtonDown.pressing()) armToAngle(ARM_BOTTOM);

	wasManual = l1 || l2;
}

void printArmPosition() {
	Brain.Screen.setCursor(1, 1);
	Brain.Screen.print("Arm: %.0f      ", motorArm.position(degrees));
}