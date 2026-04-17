#include "NocPID.h"

NocPID::NocPID(float kp, float ki, float kd) 
    : _kp(kp), _ki(ki), _kd(kd), 
      _minOutput(-255), _maxOutput(255), 
      _dt(10), _integral(0), _lastError(0), _lastTime(0) {}

void NocPID::setTunings(float kp, float ki, float kd) {
    if (kp < 0 || ki < 0 || kd < 0) return;
    _kp = kp;
    _ki = ki;
    _kd = kd;
}

void NocPID::setOutputLimits(float min, float max) {
    if (min >= max) return;
    _minOutput = min;
    _maxOutput = max;
}

void NocPID::setSampleTime(int dt_ms) {
    if (dt_ms > 0) _dt = dt_ms;
}

float NocPID::compute(float target, float current) {
    unsigned long now = millis();
    unsigned long timeChange = (now - _lastTime);

    if (timeChange >= _dt) {
        float error = target - current;
        float dError = (error - _lastError);
        
        // Proportional term
        float pOut = _kp * error;
        
        // Integral term with anti-windup
        _integral += _ki * error;
        if (_integral > _maxOutput) _integral = _maxOutput;
        else if (_integral < _minOutput) _integral = _minOutput;
        
        // Derivative term
        float dOut = _kd * dError;
        
        float output = pOut + _integral + dOut;
        
        // Clamp output
        if (output > _maxOutput) output = _maxOutput;
        else if (output < _minOutput) output = _minOutput;
        
        // Remember values for next time
        _lastError = error;
        _lastTime = now;
        
        return output;
    }
    
    return 0; // Or return last output
}
