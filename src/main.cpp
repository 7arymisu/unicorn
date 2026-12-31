// ----------------------------------------------------------------------------
//    Project: unicorn
//    Author: Taryn Huang
// ----------------------------------------------------------------------------

#include "vex.h"
#include "robot-config.h"
#include "subsystems/arm.h"
#include "subsystems/drive.h"
#include "autons.h"
#include "auton-selector.h"

using namespace vex;

competition Competition;

void pre_auton() {
	chooseAuton();
}

void autonomous() {
	Brain.Screen.clearScreen();
	Brain.Screen.print("autonomous code");

	switch (getSelectedAuton()) {
		case 0: autonStraight();      break;  // Red 1
		case 1: autonWithTurn(left);  break;  // Red 2
		case 2: autonStraight();      break;  // Blue 1
		case 3: autonWithTurn(right); break;  // Blue 2
	}
}

void usercontrol() {
	Brain.Screen.clearScreen();
	while (true) {
		updateDrive();
		setupArm();
		updateArm();
		wait(20, msec);
	}
}

int main() {
	// Set up motors
	vexcodeInit();

	Competition.autonomous(autonomous);
	Competition.drivercontrol(usercontrol);

	pre_auton();

	// Prevent main from exiting
	while (true) {
		displayArmPosition();
		displayArmStatus();
		wait(20, msec);
	}
}