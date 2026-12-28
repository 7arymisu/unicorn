#include <stdlib.h>
#include "robot-config.h"
#include "autons.h"

using namespace vex;

brain Brain;
controller Controller1 = controller(primary);
motor motorArm = motor(PORT1, ratio18_1, false);
motor LeftDriveSmart = motor(PORT12, ratio18_1, false);
motor RightDriveSmart = motor(PORT11, ratio18_1, true);
drivetrain Drivetrain = drivetrain(LeftDriveSmart, RightDriveSmart, 319.19, 294.89399999999995, 39.878, mm, 1);

// Seeds the random number generator
static void initializeRandomSeed() {
	int systemTime = Brain.Timer.systemHighResolution();
	double batteryCurrent = Brain.Battery.current();
	double batteryVoltage = Brain.Battery.voltage(voltageUnits::mV);

	int seed = int(batteryVoltage + batteryCurrent * 100) + systemTime;
	srand(seed);
}

void vexcodeInit() {
	initializeRandomSeed();

	motorArm.setStopping(hold);
	motorArm.setPosition(0, degrees);
	Drivetrain.setDriveVelocity(AUTON_DRIVE_PCT, percent);
	Drivetrain.setTurnVelocity(AUTON_TURN_PCT, percent);
}
