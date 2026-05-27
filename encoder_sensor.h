// encoder_sensor.h
#ifndef ENCODER_SENSOR_H
#define ENCODER_SENSOR_H

void initEncoders();
void updateEncoders();
float getLeftVelocity();   // rad/s
float getRightVelocity();  // rad/s
void resetEncoders();

#endif