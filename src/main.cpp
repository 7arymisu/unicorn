#pragma region VEXcode Generated Robot Configuration
// Make sure all required headers are included.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


#include "vex.h"

using namespace vex;

// Brain should be defined by default
brain Brain;


// START V5 MACROS
#define waitUntil(condition)                                                   \
  do {                                                                         \
	wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
// END V5 MACROS


// Robot configuration code.
controller Controller1 = controller(primary);
motor motorArm = motor(PORT1, ratio18_1, false);

motor LeftDriveSmart = motor(PORT12, ratio18_1, false);
motor RightDriveSmart = motor(PORT11, ratio18_1, true);
drivetrain Drivetrain = drivetrain(LeftDriveSmart, RightDriveSmart, 319.19, 294.89399999999995, 39.878, mm, 1);



// generating and setting random seed
void initializeRandomSeed(){
  int systemTime = Brain.Timer.systemHighResolution();
  double batteryCurrent = Brain.Battery.current();
  double batteryVoltage = Brain.Battery.voltage(voltageUnits::mV);

  // Combine these values into a single integer
  int seed = int(batteryVoltage + batteryCurrent * 100) + systemTime;

  // Set the seed
  srand(seed);
}



void vexcodeInit() {

  //Initializing random seed.
  initializeRandomSeed(); 
}


// Helper to make playing sounds from the V5 in VEXcode easier and
// keeps the code cleaner by making it clear what is happening.
void playVexcodeSound(const char *soundName) {
  printf("VEXPlaySound:%s\n", soundName);
  wait(5, msec);
}



// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;

#pragma endregion VEXcode Generated Robot Configuration

// ----------------------------------------------------------------------------
//
//    Project: unicorn
//    Author: Taryn Huang
//    Created:
//    Configuration:
//
// ----------------------------------------------------------------------------

// ---------- Constants ----------
// Arm positions (degrees)
const double ARM_BOTTOM    = 0;
const double ARM_PICKUP    = 135;
const double ARM_TOP       = 550;
const double ARM_BACK      = 1400;
const double ARM_TOLERANCE = 5;

// Arm movement
const int ARM_SPEED_PCT          = 50;
const int ARM_FAST_PCT           = 75;
const int ARM_MOVE_TIMEOUT_MS    = 3000;
const int ARM_STALL_GRACE_MS     = 300;
const int ARM_STALL_VELOCITY_PCT = 3;

// Driving
const int    AUTON_DRIVE_PCT     = 50;  // teleop goes up to 100
const int    AUTON_TURN_PCT      = 40;
const int    DRIVE_DEADBAND      = 5;
const double AUTON_DRIVE_IN      = 42.0;
const double AUTON_FIRST_LEG_IN  = 55.0;
const double AUTON_SECOND_LEG_IN = 33.0;
const double AUTON_BACKOUT_IN    = 12.0;

// Auton selector
const int NUM_AUTONS = 4;
const char* autonNames[NUM_AUTONS] = {"Red 1", "Red 2", "Blue 1", "Blue 2"};
volatile int selectedAuton = 0;

// ---------- Arm ----------
bool armStalled(timer &t) {
	return t.time(msec) > ARM_STALL_GRACE_MS &&
		fabs(motorArm.velocity(percent)) < ARM_STALL_VELOCITY_PCT;
}

// Moves the arm to a target angle, giving up on a stall or timeout
void armToAngle(double target, int speed = ARM_SPEED_PCT) {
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

// ---------- Driver control ----------
int clampPct(int v) {
	if (v > 100) return 100;
	if (v < -100) return -100;
	return v;
}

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

void updateArm() {
	if      (Controller1.ButtonA.pressing())    armToAngle(ARM_PICKUP, ARM_FAST_PCT);
	else if (Controller1.ButtonB.pressing())    armToAngle(ARM_BACK, ARM_FAST_PCT);
	else if (Controller1.ButtonUp.pressing())   armToAngle(ARM_TOP);
	else if (Controller1.ButtonDown.pressing()) armToAngle(ARM_BOTTOM);
	else if (Controller1.ButtonL1.pressing())   motorArm.spin(forward, ARM_SPEED_PCT, percent);
	else if (Controller1.ButtonL2.pressing())   motorArm.spin(reverse, ARM_SPEED_PCT, percent);
	else                                        motorArm.stop();
}

void userControl() {
	Brain.Screen.clearScreen();
	while (true) {
		updateDrive();
		updateArm();
		wait(20, msec);
	}
}

// ---------- Autonomous ----------
void drive(directionType dir, double distance) {
	Drivetrain.driveFor(dir, distance, inches);
}

// Lower the arm onto the peg, then back away
void placeAndBackOut() {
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

void autonomous() {
	Brain.Screen.clearScreen();
	Brain.Screen.print("autonomous code");

	switch (selectedAuton) {
		case 0: autonStraight();      break;  // Red 1
		case 1: autonWithTurn(left);  break;  // Red 2
		case 2: autonStraight();      break;  // Blue 1
		case 3: autonWithTurn(right); break;  // Blue 2
	}
}

// ---------- Screen and auton selector ----------
void printArmPosition() {
	Brain.Screen.setCursor(1, 1);
	Brain.Screen.print("Arm: %.0f      ", motorArm.position(degrees));
}

void printSelectedAuton() {
	Brain.Screen.setCursor(2, 1);
	Brain.Screen.print("Auton: %s      ", autonNames[selectedAuton]);

	Controller1.Screen.clearScreen();
	wait(50, msec);
	Controller1.Screen.setCursor(1, 1);
	Controller1.Screen.print("Auton: %s", autonNames[selectedAuton]);
}

// Left/Right to choose, hold X to lock it in
void chooseAuton() {
	bool wasLeft = false;
	bool wasRight = false;
	printSelectedAuton();

	while (true) {
		bool left  = Controller1.ButtonLeft.pressing();
		bool right = Controller1.ButtonRight.pressing();

		// only react to new presses, so holding a button moves one step
		if (left && !wasLeft) {
			selectedAuton = (selectedAuton - 1 + NUM_AUTONS) % NUM_AUTONS;
			printSelectedAuton();
		}
		if (right && !wasRight) {
			selectedAuton = (selectedAuton + 1) % NUM_AUTONS;
			printSelectedAuton();
		}
		wasLeft = left;
		wasRight = right;

		if (Controller1.ButtonX.pressing()) {
			wait(600, msec);
			if (Controller1.ButtonX.pressing()) {
				Controller1.rumble("..");
				Controller1.Screen.setCursor(2, 1);
				Controller1.Screen.print("Locked in");
				break;
			}
		}

		printArmPosition();
		wait(20, msec);
	}
}

// ---------- Setup ----------
void configureMotors() {
	motorArm.setStopping(hold);
	motorArm.setPosition(0, degrees);
	Drivetrain.setDriveVelocity(AUTON_DRIVE_PCT, percent);
	Drivetrain.setTurnVelocity(AUTON_TURN_PCT, percent);
}

void preAutonomous() {
	Brain.Screen.clearScreen();
	Brain.Screen.print("pre auton code");
	wait(1, seconds);
	Brain.Screen.clearScreen();
}

int main() {
	// Initializing Robot Configuration. DO NOT REMOVE!
	vexcodeInit();
	// Configure first so motors are ready before any match callback runs
	configureMotors();

	competition Competition;
	Competition.autonomous(autonomous);
	Competition.drivercontrol(userControl);

	preAutonomous();
	chooseAuton();

	// Prevent main from exiting
	while (true) {
		printArmPosition();
		wait(20, msec);
	}
}
