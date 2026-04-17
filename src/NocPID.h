#ifndef NOC_PID_H
#define NOC_PID_H

#include <Arduino.h>

class NocPID {
public:
    NocPID(float kp, float ki, float kd);

    void setTunings(float kp, float ki, float kd);
    void setOutputLimits(float min, float max);
    void setSampleTime(int dt_ms);
    
    float compute(float target, float current);
    
    float getKp() const { return _kp; }
    float getKi() const { return _ki; }
    float getKd() const { return _kd; }

private:
    float _kp, _ki, _kd;
    float _minOutput, _maxOutput;
    int _dt; // Sample time in milliseconds
    
    float _integral;
    float _lastError;
    unsigned long _lastTime;
};

#endif
