#include "auton-selector.h"
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const int NUM_AUTONS = 4;
static const char* autonNames[NUM_AUTONS] = {"Red 1", "Red 2", "Blue 1", "Blue 2"};
static volatile int auton = 0;

int getAuton() {
	return auton;
}

static void displayAuton() {
	Brain.Screen.setCursor(2, 1);
	Brain.Screen.print("Auton: %s      ", autonNames[auton]);

	Controller1.Screen.clearScreen();
	wait(50, msec);
	Controller1.Screen.setCursor(1, 1);
	Controller1.Screen.print("Auton: %s", autonNames[auton]);
}

// Left/Right to choose, hold X to lock it in
void autonSelector() {
	bool wasLeft = false;
	bool wasRight = false;
	displayAuton();

	while (true) {
		bool left  = Controller1.ButtonLeft.pressing();
		bool right = Controller1.ButtonRight.pressing();

		// Only react to new presses
		if (left && !wasLeft) {
			auton = (auton - 1 + NUM_AUTONS) % NUM_AUTONS;
			displayAuton();
		}
		if (right && !wasRight) {
			auton = (auton + 1) % NUM_AUTONS;
			displayAuton();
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

		displayArmPosition();
		displayArmStatus();
		wait(20, msec);
	}
}
