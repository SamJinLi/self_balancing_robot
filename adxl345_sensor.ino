#include <Arduino.h>
#include <Wire.h>
#include "adxl345_sensor.h"

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

static float accelX = 0, accelY = 0, accelZ = 0;
static float pitch = 0, roll = 0;
static bool available = false;

// 默认配置：倒置安装
static ADXL345Orientation orientation = {
  .upsideDown = true,
  .swapXY = false,
  .invertX = false,
  .invertY = false,
  .invertZ = false
};

void initADXL345() {
  // if (!accel.begin()) {
  //   Serial.println("ADXL345 not found!");
  //   available = false;
  //   return;
  // }
  accel.begin();
  
  // 配置量程：±16G（适合自平衡车）
  accel.setRange(ADXL345_RANGE_16_G);
  
  // 设置数据速率：100Hz（足够快）
  accel.setDataRate(ADXL345_DATARATE_100_HZ);
  
  available = true;
  Serial.println("ADXL345 initialized (upside down configured)");
}

void updateADXL345() {
  if (!available) return;
  
  sensors_event_t event;
  accel.getEvent(&event);
  
  // 原始加速度值 (m/s²)
  float rawX = event.acceleration.x;
  float rawY = event.acceleration.y;
  float rawZ = event.acceleration.z;
  
  // 应用方向配置
  if (orientation.upsideDown) {
    // 倒置安装：Z轴反向，X和Y也相应调整
    rawX = -rawX;
    rawY = -rawY;
    rawZ = -rawZ;
  }
  
  if (orientation.swapXY) {
    float temp = rawX;
    rawX = rawY;
    rawY = temp;
  }
  
  if (orientation.invertX) rawX = -rawX;
  if (orientation.invertY) rawY = -rawY;
  if (orientation.invertZ) rawZ = -rawZ;
  
  accelX = rawX;
  accelY = rawY;
  accelZ = rawZ;
  
  // 计算俯仰角（弧度）
  // pitch = atan2(-accelX, sqrt(accelY² + accelZ²))
  pitch = atan2(accelX, sqrt(accelY * accelY + accelZ * accelZ));
  
  // 计算横滚角（弧度）
  // roll = atan2(accelY, accelZ)
  roll = atan2(accelY, accelZ);
}

float getADXL345Pitch() {
  return pitch;
}

float getADXL345Roll() {
  return roll;
}

float getADXL345AccelX() {
  return accelX;
}

float getADXL345AccelY() {
  return accelY;
}

float getADXL345AccelZ() {
  return accelZ;
}

void setADXL345Orientation(const ADXL345Orientation& config) {
  orientation = config;
  Serial.println("ADXL345 orientation updated");
}

bool isADXL345Available() {
  return available;
}