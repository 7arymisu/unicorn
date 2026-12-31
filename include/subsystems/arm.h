#pragma once

// Arm positions
const double ARM_BOTTOM = 0;
const double ARM_PICKUP = 135;
const double ARM_TOP    = 550;
const double ARM_BACK   = 1400;

// Arm speeds
const int ARM_SPEED_PCT = 50;
const int ARM_FAST_PCT  = 75;

void armToAngle(double target, int speed = ARM_FAST_PCT);
bool isStalling();
void setupArm();
void updateArm();
void displayArmPosition();
void displayArmStatus();