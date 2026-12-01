#include "ACB_Biped_Robot.h"
#include "AceBot.h"

AceBot::AceBot() {
}

void AceBot::begin() {
  servo_5.attach(5, SERVOMIN, SERVOMAX);    // YL (Pierna/Pie Izquierdo sup)
  servo_16.attach(16, SERVOMIN, SERVOMAX);  // RL (Pie Izquierdo inf)
  servo_18.attach(18, SERVOMIN, SERVOMAX);  // YR (Pierna/Pie Derecho sup)
  servo_17.attach(17, SERVOMIN, SERVOMAX);  // RR (Pie Derecho inf)
  Ultrasonic_Init();
  Servo_PROGRAM_Zero();
  delay(1000);
}

// --------------------------------------------------
static const int Stop[][ALLMATRIX] = {
  { 90, 90, 90, 90, 300 },
};

void AceBot::stop() {
  Servo_PROGRAM_Run(Stop, 1);
}

// --------------------------------------------------
static const int Forward[][ALLMATRIX] = {
  { 70, 110, 70, 120, 300 },
  { 60, 90, 60, 90, 300 },
  { 110, 50, 110, 60, 300 },
  { 105, 90, 105, 90, 300 },
};

void AceBot::forward(uint8_t steps) {
  for (uint8_t i = 0; i < steps; i++)
    Servo_PROGRAM_Run(Forward, 4);
}

// --------------------------------------------------
static const int Backward[][ALLMATRIX] PROGMEM = {
  { 120, 75, 110, 110, 300 },
  { 90, 100, 110, 75, 300 },
  { 60, 75, 65, 90, 300 },
  { 60, 90, 60, 90, 300 },
};

void AceBot::backward(uint8_t steps) {
  for (uint8_t i = 0; i < steps; i++)
    Servo_PROGRAM_Run(Backward, 4);
}

// --------------------------------------------------
static const int Leftward[][ALLMATRIX] PROGMEM = {
  { 90, 60, 125, 90, 300 },
  { 60, 60, 125, 90, 300 },
  { 60, 90, 125, 90, 300 },
  { 60, 120, 55, 120, 300 },
  { 60, 90, 55, 90, 300 },
  { 80, 90, 90, 90, 150 },
};

void AceBot::leftward(uint8_t steps) {
  for (uint8_t i = 0; i < steps; i++)
    Servo_PROGRAM_Run(Leftward, 6);
}

// --------------------------------------------------
static const int Rightward[][ALLMATRIX] PROGMEM = {
  { 50, 90, 90, 120, 300 },
  { 50, 90, 130, 120, 300 },
  { 50, 90, 130, 90, 300 },
  { 120, 50, 130, 60, 300 },
  { 120, 90, 130, 90, 300 },
  { 90, 90, 80, 90, 150 },
};

void AceBot::rightward(uint8_t steps) {
  for (uint8_t i = 0; i < steps; i++)
    Servo_PROGRAM_Run(Rightward, 6);
}

// --------------------------------------------------
static const int LeftTilt[][ALLMATRIX] PROGMEM = {
  { 90, 90, 82, 70, 500 },
  { 90, 135, 80, 105, 500 },
  { 90, 163, 50, 120, 500 },
  { 90, 163, 90, 130, 500 },
  { 90, 90, 90, 130, 500 },
  { 90, 163, 90, 130, 500 },
  { 90, 163, 50, 120, 500 },
  { 90, 158, 60, 120, 500 },
  { 90, 135, 80, 105, 500 },
  { 90, 90, 82, 70, 500 },
  { 90, 90, 90, 90, 300 },
};

void AceBot::leftTilt() {
  Servo_PROGRAM_Run(LeftTilt, 11);
}

// --------------------------------------------------
static const int RightTilt[][ALLMATRIX] PROGMEM = {
  { 96, 110, 90, 90, 500 },
  { 100, 75, 90, 45, 500 },
  { 130, 60, 90, 20, 500 },
  { 90, 50, 90, 20, 500 },
  { 90, 50, 90, 90, 500 },
  { 90, 50, 90, 20, 500 },
  { 130, 60, 90, 20, 500 },
  { 120, 60, 90, 25, 500 },
  { 100, 75, 90, 45, 500 },
  { 96, 110, 90, 90, 500 },
  { 90, 90, 90, 90, 300 },
};

void AceBot::rightTilt() {
  Servo_PROGRAM_Run(RightTilt, 11);
}

// --------------------------------------------------
