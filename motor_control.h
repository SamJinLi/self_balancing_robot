// motor_control.h
#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

void initMotors();
void setLeftMotor(int pwm);
void setRightMotor(int pwm);
void setBothMotors(int leftPwm, int rightPwm);
void stopMotors();

#endif