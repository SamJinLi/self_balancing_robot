// mpu6050_sensor.h
#ifndef MPU6050_SENSOR_H
#define MPU6050_SENSOR_H

void initMPU6050();
void updateMPU6050();
float getPitch();        // radians
float getPitchRate();    // rad/s
float getRoll();         // radians
float getRollRate();     // rad/s

#endif