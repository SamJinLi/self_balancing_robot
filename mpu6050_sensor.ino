// mpu6050_sensor.cpp
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "config.h"
#include "mpu6050_sensor.h"

Adafruit_MPU6050 mpu;

static float pitch = 0;
static float pitchRate = 0;
static float roll = 0;
static float rollRate = 0;
static unsigned long lastMPU6050Time = 0;

void initMPU6050() {
  // if (!mpu.begin()) {
  //   Serial.println("MPU6050 not found!");
  //   return;
  // }

  mpu.begin();
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  
  lastMPU6050Time = micros();
  Serial.println("MPU6050 initialized");
}

void updateMPU6050() {
  unsigned long now = micros();
  float dt = (now - lastMPU6050Time) / 1000000.0;
  if (dt > 0.05) dt = 0.05;
  
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  // Gyro rates (rad/s)
  pitchRate = g.gyro.x;
  rollRate = g.gyro.y;
  
  // Accelerometer angle (radians)
  float accelPitch = atan2(-a.acceleration.x, 
                           sqrt(a.acceleration.y * a.acceleration.y + 
                                a.acceleration.z * a.acceleration.z));
  float accelRoll = atan2(a.acceleration.y, a.acceleration.z);
  
  // Complementary filter
  pitch = COMPLEMENTARY_ALPHA * (pitch + pitchRate * dt) + (1 - COMPLEMENTARY_ALPHA) * accelPitch;
  roll = COMPLEMENTARY_ALPHA * (roll + rollRate * dt) + (1 - COMPLEMENTARY_ALPHA) * accelRoll;
  
  lastMPU6050Time = now;
}

float getPitch() { return -pitch; }
float getPitchRate() { return pitchRate; }
float getRoll() { return roll; }
float getRollRate() { return rollRate; }