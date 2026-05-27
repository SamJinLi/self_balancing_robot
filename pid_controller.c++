// pid_controller.cpp
#include <Arduino.h>
#include "pid_controller.h"

PIDController::PIDController(float kp, float ki, float kd) {
  setGains(kp, ki, kd);
  _lastTime = micros();
}

void PIDController::setGains(float kp, float ki, float kd) {
  _kp = kp;
  _ki = ki;
  _kd = kd;
}

float PIDController::update(float setpoint, float actual) {
  unsigned long now = micros();
  float dt = (now - _lastTime) / 1000000.0;
  if (dt > 0.05) dt = 0.05;
  
  _error = setpoint - actual;
  
  float P = _kp * _error;
  
  _integral += _error * dt;
  // Anti-windup
  float maxIntegral = 255.0 / _ki;
  if (_ki > 0) {
    _integral = constrain(_integral, -maxIntegral, maxIntegral);
  }
  float I = _ki * _integral;
  
  _derivative = (_error - _lastError) / dt;
  float D = _kd * _derivative;
  
  float output = P + I + D;
  output = constrain(output, -255, 255);
  
  _lastError = _error;
  _lastTime = now;
  
  return output;
}

void PIDController::reset() {
  _error = 0;
  _lastError = 0;
  _integral = 0;
  _derivative = 0;
}