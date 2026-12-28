#pragma once
#include "vex.h"

// Auton-only drivetrain speeds
const int AUTON_DRIVE_PCT = 50;
const int AUTON_TURN_PCT  = 40;

void autonStraight();
void autonWithTurn(vex::turnType direction);
