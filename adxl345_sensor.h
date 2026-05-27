// adxl345_sensor.h
#ifndef ADXL345_SENSOR_H
#define ADXL345_SENSOR_H

#include <Adafruit_ADXL345_U.h>

// 安装方向配置
struct ADXL345Orientation {
  bool upsideDown = true;      // 倒置安装
  bool swapXY = false;         // 是否交换X/Y轴
  bool invertX = false;        // 反转X轴
  bool invertY = false;        // 反转Y轴
  bool invertZ = false;        // 反转Z轴
};

void initADXL345();
void updateADXL345();
float getADXL345Pitch();       // 弧度
float getADXL345Roll();        // 弧度
float getADXL345AccelX();      // m/s²
float getADXL345AccelY();      // m/s²
float getADXL345AccelZ();      // m/s²
void setADXL345Orientation(const ADXL345Orientation& config);
bool isADXL345Available();

#endif