#include "autons.h"
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const double AUTON_DRIVE_IN      = 42.0;
static const double AUTON_FIRST_LEG_IN  = 55.0;
static const double AUTON_SECOND_LEG_IN = 33.0;
static const double AUTON_BACKOUT_IN    = 12.0;

static void drive(directionType dir, double distance) {
	Drivetrain.driveFor(dir, distance, inches);
}

// Lower the arm onto the peg, then back away
static void placeAndBackOut() {
	armToAngle(ARM_BOTTOM);
	wait(1, seconds);
	drive(reverse, AUTON_BACKOUT_IN);
}

// Red 1 and Blue 1: straight to the peg
void autonStraight() {
	armToAngle(ARM_TOP);
	wait(1, seconds);
	drive(forward, AUTON_DRIVE_IN);
	wait(2, seconds);
	placeAndBackOut();
}

// Red 2 and Blue 2: drive, turn, drive to the peg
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