// sensor_fusion.h
#ifndef SENSOR_FUSION_H
#define SENSOR_FUSION_H

// 传感器选择
enum SensorType {
  SENSOR_MPU6050_ONLY,
  SENSOR_ADXL345_ONLY,
  SENSOR_FUSION_BOTH
};

// 方向配置
struct OrientationConfig {
  bool invertPitch = false;      // 反转俯仰角
  bool invertRoll = false;       // 反转横滚角
  bool invertYaw = false;        // 反转偏航角
  bool invertGyroX = false;      // 反转陀螺仪X轴
  bool invertGyroY = false;
  bool invertGyroZ = false;
};

// 初始化传感器融合
void initSensorFusion(SensorType type = SENSOR_MPU6050_ONLY);

// 统一的角度读取接口
float getPitch();      // 返回弧度，方向已校正
float getRoll();       // 返回弧度，方向已校正
float getGyroX();      // 返回 rad/s，方向已校正

// 配置方向（用于调试）
void setOrientationConfig(const OrientationConfig& config);
void invertPitchDirection(bool invert);  // 快速反转俯仰角

// 传感器状态
bool isMPU6050Available();
bool isADXL345Available();

#endif