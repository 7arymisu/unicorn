#pragma once
#include "vex.h"

extern vex::brain Brain;
extern vex::controller Controller1;
extern vex::motor motorArm;
extern vex::motor LeftDriveSmart;
extern vex::motor RightDriveSmart;
extern vex::drivetrain Drivetrain;

void vexcodeInit();
