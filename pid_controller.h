// pid_controller.h
#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

class PIDController {
  public:
    PIDController(float kp, float ki, float kd);
    void setGains(float kp, float ki, float kd);
    int update(float setpoint, float actual);
    void reset();
    
  private:
    float _kp, _ki, _kd;
    float _error = 0;
    float _lastError = 0;
    float _integral = 0;
    float _rawDerivative = 0;
    unsigned long _lastTime = 0;
};

#endif
