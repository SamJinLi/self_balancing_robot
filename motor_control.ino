// motor_control.cpp
#include <Arduino.h>
#include "config.h"
#include "motor_control.h"

void initMotors() {
  pinMode(RIGHT_PWM, OUTPUT);
  pinMode(RIGHT_M1, OUTPUT);
  pinMode(RIGHT_M2, OUTPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(LEFT_M2, OUTPUT);
  pinMode(LEFT_M1, OUTPUT);
  
  ledcAttachChannel(RIGHT_PWM, FREQ, PWM_RESOLUTION, 0);
  ledcAttachChannel(LEFT_PWM, FREQ, PWM_RESOLUTION, 1);
  
  stopMotors();
}

void setLeftMotor(int pwm) {
  pwm = constrain(pwm, -255, 255);
  
  if (pwm > 0) {
    ledcWrite(LEFT_PWM, pwm);
    digitalWrite(LEFT_M1, LOW);
    digitalWrite(LEFT_M2, HIGH);
  } else if (pwm < 0) {
    ledcWrite(LEFT_PWM, -pwm);
    digitalWrite(LEFT_M1, HIGH);
    digitalWrite(LEFT_M2, LOW);
  } else {
    ledcWrite(LEFT_PWM, 0);
    digitalWrite(LEFT_M1, LOW);
    digitalWrite(LEFT_M2, LOW);
  }
}

void setRightMotor(int pwm) {
  pwm = constrain(pwm, -255, 255);
  
  if (pwm > 0) {
    ledcWrite(RIGHT_PWM, pwm);
    digitalWrite(RIGHT_M1, HIGH);
    digitalWrite(RIGHT_M2, LOW);
  } else if (pwm < 0) {
    ledcWrite(RIGHT_PWM, -pwm);
    digitalWrite(RIGHT_M1, LOW);
    digitalWrite(RIGHT_M2, HIGH);
  } else {
    ledcWrite(RIGHT_PWM, 0);
    digitalWrite(RIGHT_M1, LOW);
    digitalWrite(RIGHT_M2, LOW);
  }
}

void setBothMotors(int leftPwm, int rightPwm) {
  setLeftMotor(leftPwm);
  setRightMotor(rightPwm);
}

void stopMotors() {
  setBothMotors(0, 0);
}