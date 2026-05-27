// config.h
#ifndef CONFIG_H
#define CONFIG_H

// PWM properties
const int FREQ = 10000;           // 10 kHz PWM frequency
const int PWM_RESOLUTION = 8;     // 8-bit resolution (0-255)

// Motor pins
const int RIGHT_PWM = 12;
const int RIGHT_M1 = 25;
const int RIGHT_M2 = 26;
const int LEFT_PWM = 13;
const int LEFT_M2 = 27;
const int LEFT_M1 = 14;

// Hall sensor pins
const int RIGHT_C1 = 34;
const int RIGHT_C2 = 35;
const int LEFT_C1 = 32;
const int LEFT_C2 = 33;

// Encoder configuration
const float PULSES_PER_REVOLUTION = 11.0;
const float GEAR_RATIO = 30.0;
const float PULSES_PER_WHEEL_REV = PULSES_PER_REVOLUTION * GEAR_RATIO;
const float RADIANS_PER_PULSE = (2.0 * PI) / PULSES_PER_WHEEL_REV;

// PID constants
const float DEFAULT_KP = 1.5;
const float DEFAULT_KI = 0.1;
const float DEFAULT_KD = 0.2;

// Filter constants
const float COMPLEMENTARY_ALPHA = 0.96;
const float LOWPASS_ALPHA = 0.3;

#endif