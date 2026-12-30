#include "autons.h"
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const double AUTON_DRIVE_IN      = 42.0;
static const double AUTON_FIRST_LEG_IN  = 55.0;
static const double AUTON_SECOND_LEG_IN = 33.0;
static const double AUTON_BACKOUT_IN    = 12.0;

static const int    ARM_TIMEOUT_MS    = 1000;

// Wiggle tuning
static const int    REVERSE_PCT       = 35;
static const double WIGGLE_DEG        = 40;
static const int    WIGGLE_PCT        = 40;
static const int    WIGGLE_PERIOD_MS  = 200;
static const int    REVERSE_TIMEOUT_MS = 1500;

static void drive(directionType dir, double distance) {
	Drivetrain.driveFor(dir, distance, inches);
}

static void wiggleFree() {
	double current = motorArm.position(degrees);
	timer t;
	Drivetrain.driveFor(reverse, AUTON_BACKOUT_IN, inches,
		REVERSE_PCT, velocityUnits::pct, false);

	while (!Drivetrain.isDone() && t.time(msec) < REVERSE_TIMEOUT_MS) {
		armToAngle(current + WIGGLE_DEG, WIGGLE_PCT);
		wait(WIGGLE_PERIOD_MS, msec);
		armToAngle(current, WIGGLE_PCT);
		wait(WIGGLE_PERIOD_MS, msec);
	}

	Drivetrain.stop();
	Drivetrain.setDriveVelocity(AUTON_DRIVE_PCT, percent);
}

// Score routine
static void score() {
    armToAngle(ARM_BOTTOM);

	timer t;
    if (t.time(msec) > ARM_TIMEOUT_MS) {
            motorArm.stop();
            return;
        }

    wiggleFree();
}

// Straight to the peg
void autonStraight() {
	armToAngle(ARM_TOP);
	wait(250, msec);
	drive(forward, AUTON_DRIVE_IN);
	wait(500, msec);
	score();
}

// Drive, turn, drive to the peg
void autonWithTurn(turnType direction) {
	armToAngle(ARM_TOP);
	wait(250, msec);
	drive(forward, AUTON_FIRST_LEG_IN);
	wait(500, msec);
	Drivetrain.turnFor(direction, 90, degrees);
	wait(500, msec);
	drive(forward, AUTON_SECOND_LEG_IN);
	wait(500, msec);
	score();
}