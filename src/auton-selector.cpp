#include "auton-selector.h"
#include "subsystems/arm.h"
#include "robot-config.h"

using namespace vex;

static const int NUM_AUTONS = 4;
static const char* autonNames[NUM_AUTONS] = {"Red 1", "Red 2", "Blue 1", "Blue 2"};
static volatile int selectedAuton = 0;

int getSelectedAuton() {
	return selectedAuton;
}

static void printSelectedAuton() {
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

		// Only react to new presses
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

		displayArmPosition();
		displayArmStatus();
		wait(20, msec);
	}
}
