// self_balancing_robot.ino
#include "config.h"
#include "motor_control.h"
#include "encoder_sensor.h"
#include "sensor_fusion.h"
#include "pid_controller.h"

// Create PID controller for balancing
PIDController balancePID(DEFAULT_KP, DEFAULT_KI, DEFAULT_KD);

// Variables
float targetAngle = 0.0;  // radians (0 = upright)
float motorOutput = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Initialize all subsystems
  initMotors();
  initEncoders();
  initSensorFusion(SENSOR_ADXL345_ONLY);
  
  Serial.println("Self-balancing robot ready!");
  Serial.println("Place robot upright and press any key to start...");
  
  while (!Serial.available()) {
    delay(100);
  }
  Serial.read();
  
  balancePID.reset();
  Serial.println("Running!");
}

void loop() {
  static unsigned long lastControl = 0;
  unsigned long now = millis();
  
  // Run control loop at 100 Hz (every 10ms)
  if (now - lastControl >= 4) {
    lastControl = now;
    
    // Update sensors
    updateMPU6050();
    updateEncoders();
    
    // Get current pitch angle (radians)
    float currentAngle = getFusedPitch();
    
    // Compute PID output
    motorOutput = balancePID.update(targetAngle, currentAngle);
    
    // Apply to motors (same output for both for balancing)
    setBothMotors(motorOutput, motorOutput);
    
    // Debug output every 100ms
    static unsigned long lastPrint = 0;
    if (now - lastPrint >= 100) {
      lastPrint = now;
      Serial.print("Angle(rad):"); Serial.print(currentAngle, 3); Serial.print(",");
      Serial.print("Output:"); Serial.print(motorOutput); Serial.print(",");
      Serial.print("L_vel:"); Serial.print(getLeftVelocity(), 2); Serial.print(",");
      Serial.print("R_vel:"); Serial.println(getRightVelocity(), 2);
    }
  }
}
