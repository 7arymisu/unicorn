#include "autons.h"
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const double AUTON_DRIVE_IN      = 42.0;
static const double AUTON_FIRST_LEG_IN  = 55.0;
static const double AUTON_SECOND_LEG_IN = 33.0;
static const double AUTON_BACKOUT_IN    = 12.0;

// Wiggle tuning
static const int    BACKOUT_PCT       = 15;
static const double WIGGLE_DEG        = 40;
static const int    WIGGLE_PCT        = 40;
static const int    WIGGLE_PERIOD_MS  = 200;
static const int    BACKOUT_TIMEOUT_MS = 4000;

static void drive(directionType dir, double distance) {
	Drivetrain.driveFor(dir, distance, inches);
}

static void wiggleFree() {
	double current = motorArm.position(degrees);
	bool goingUp = true;
	timer t;

	Drivetrain.driveFor(reverse, AUTON_BACKOUT_IN, inches,
		BACKOUT_PCT, velocityUnits::pct, false);

	while (!Drivetrain.isDone() && t.time(msec) < BACKOUT_TIMEOUT_MS) {
		motorArm.spinToPosition(goingUp ? current + WIGGLE_DEG : current, degrees,
			WIGGLE_PCT, velocityUnits::pct, false);
		goingUp = !goingUp;
		wait(WIGGLE_PERIOD_MS, msec);
	}

	Drivetrain.stop();
	motorArm.stop();
	Drivetrain.setDriveVelocity(AUTON_DRIVE_PCT, percent);
}

// Score routine
static void placeAndBackOut() {
	armToAngle(ARM_BOTTOM);
	wait(1, seconds);
	wiggleFree();
}

// Straight to the peg
void autonStraight() {
	armToAngle(ARM_TOP);
	wait(1, seconds);
	drive(forward, AUTON_DRIVE_IN);
	wait(2, seconds);
	placeAndBackOut();
}

// Drive, turn, drive to the peg
void autonWithTurn(turnType direction) {
	armToAngle(ARM_TOP);
	wait(1, seconds);
	drive(forward, AUTON_FIRST_LEG_IN);
	wait(1, seconds);
	Drivetrain.turnFor(direction, 90, degrees);
	wait(1, seconds);
	drive(forward, AUTON_SECOND_LEG_IN);
	wait(1, seconds);
	placeAndBackOut();
}