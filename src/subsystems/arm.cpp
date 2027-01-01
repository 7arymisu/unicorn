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

void setupArm() {
    Controller1.ButtonL1.pressed(manualUp);
    Controller1.ButtonL1.released(stopArm);
    Controller1.ButtonL2.pressed(manualDown);
    Controller1.ButtonL2.released(stopArm);

    Controller1.ButtonA.pressed(pickup);
    Controller1.ButtonB.pressed(back);
    Controller1.ButtonUp.pressed(top);
    Controller1.ButtonDown.pressed(bottom);
}

// Stop arm if stalling
void updateArm() {
	if (isRunning && isStalling()) {
		stopArm();
	}
}

void displayArmPosition() {
	Controller1.Screen.setCursor(2, 1);
	Controller1.Screen.print("Arm: %.0f      ", motorArm.position(degrees));
}

void displayArmStatus() {
	Controller1.Screen.setCursor(3, 1);
	Controller1.Screen.print("Stalling?: %s      ", isStalling() ? "YES" : "NO");
}