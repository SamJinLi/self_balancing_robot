// encoder_sensor.cpp
#include <Arduino.h>
#include "config.h"
#include "encoder_sensor.h"

volatile long rightCount = 0;
volatile long leftCount = 0;
volatile bool lastRightC1 = false;
volatile bool lastLeftC1 = false;
volatile bool rightDirection = true;
volatile bool leftDirection = true;

static long lastRightCount = 0;
static long lastLeftCount = 0;
static unsigned long lastTime = 0;
static float leftVelocity = 0;
static float rightVelocity = 0;

void IRAM_ATTR rightISR() {
  bool c1 = digitalRead(RIGHT_C1);
  bool c2 = digitalRead(RIGHT_C2);
  
  if (c1 != lastRightC1) {
    if (c1 == c2) {
      rightCount--;
      rightDirection = false;
    } else {
      rightCount++;
      rightDirection = true;
    }
    lastRightC1 = c1;
  }
}

void IRAM_ATTR leftISR() {
  bool c1 = digitalRead(LEFT_C1);
  bool c2 = digitalRead(LEFT_C2);
  
  if (c1 != lastLeftC1) {
    if (c1 == c2) {
      leftCount--;
      leftDirection = false;
    } else {
      leftCount++;
      leftDirection = true;
    }
    lastLeftC1 = c1;
  }
}

void initEncoders() {
  pinMode(RIGHT_C1, INPUT);
  pinMode(RIGHT_C2, INPUT);
  pinMode(LEFT_C1, INPUT);
  pinMode(LEFT_C2, INPUT);
  
  lastRightC1 = digitalRead(RIGHT_C1);
  lastLeftC1 = digitalRead(LEFT_C1);
  
  attachInterrupt(digitalPinToInterrupt(RIGHT_C1), rightISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(RIGHT_C2), rightISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(LEFT_C1), leftISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(LEFT_C2), leftISR, CHANGE);
  
  lastTime = micros();
}

void updateEncoders() {
  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  if (dt > 0.05) dt = 0.05;  // Limit to 50ms max
  
  noInterrupts();
  long right = rightCount;
  long left = leftCount;
  interrupts();
  
  // Calculate velocity in rad/s
  rightVelocity = (right - lastRightCount) * RADIANS_PER_PULSE / dt;
  leftVelocity = (left - lastLeftCount) * RADIANS_PER_PULSE / dt;
  
  lastRightCount = right;
  lastLeftCount = left;
  lastTime = now;
}

float getLeftVelocity() { return leftVelocity; }
float getRightVelocity() { return rightVelocity; }

void resetEncoders() {
  noInterrupts();
  rightCount = 0;
  leftCount = 0;
  lastRightCount = 0;
  lastLeftCount = 0;
  interrupts();
}