// sensor_fusion.cpp
#include <Arduino.h>
#include "sensor_fusion.h"
#include "mpu6050_sensor.h"
#include "adxl345_sensor.h"  // 假设你会有这个

static SensorType currentSensor = SENSOR_MPU6050_ONLY;
static OrientationConfig orientation;
static float fusedPitch = 0;
static float fusedRoll = 0;
static float fusedGyroX = 0;

// 简单互补滤波（如果需要融合两个传感器）
static void fuseSensors() {
  // 读取 MPU6050
  float mpuPitch = getMPUPitch();     // 假设的原始读取函数
  float mpuGyroX = getMPUGyroX();
  
  // 如果只用 MPU6050
  if (currentSensor == SENSOR_MPU6050_ONLY) {
    fusedPitch = mpuPitch;
    fusedGyroX = mpuGyroX;
  }
  
  // 如果只用 ADXL345（只有加速度计，需要额外处理）
  else if (currentSensor == SENSOR_ADXL345_ONLY) {
    fusedPitch = getADXL345Pitch();
    // ADXL345 没有陀螺仪，只能用加速度计角度
  }
  
  // 融合两者（提高精度）
  else if (currentSensor == SENSOR_FUSION_BOTH) {
    // 互补滤波或卡尔曼滤波
    static float lastTime = micros();
    float dt = (micros() - lastTime) / 1000000.0;
    float alpha = 0.96;
    
    float adxlPitch = getADXL345Pitch();
    fusedPitch = alpha * (fusedPitch + mpuGyroX * dt) + (1 - alpha) * adxlPitch;
    lastTime = micros();
  }
  
  // 应用方向校正
  if (orientation.invertPitch) fusedPitch = -fusedPitch;
  if (orientation.invertGyroX) fusedGyroX = -fusedGyroX;
}

// 公共接口
void initSensorFusion(SensorType type) {
  currentSensor = type;
  
  if (type == SENSOR_MPU6050_ONLY || type == SENSOR_FUSION_BOTH) {
    initMPU6050();
  }
  if (type == SENSOR_ADXL345_ONLY || type == SENSOR_FUSION_BOTH) {
    // initADXL345();
  }
  
  // 默认方向配置
  orientation.invertPitch = false;
  orientation.invertGyroX = false;
}

float getPitch() {
  fuseSensors();
  return fusedPitch;
}

float getGyroX() {
  fuseSensors();
  return fusedGyroX;
}

void invertPitchDirection(bool invert) {
  orientation.invertPitch = invert;
  Serial.print("Pitch direction inverted: ");
  Serial.println(invert ? "YES" : "NO");
}

void setOrientationConfig(const OrientationConfig& config) {
  orientation = config;
}