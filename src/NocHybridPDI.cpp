#include "NocHybridPDI.h"

// Symmetric Fuzzy PD rule base
const float NocHybridPDI::rulesPD[5][5] = {
    { -1.0, -0.8, -0.6, -0.4,  0.0 }, // NB
    { -0.8, -0.6, -0.4,  0.0,  0.4 }, // NS
    { -0.6, -0.4,  0.0,  0.4,  0.6 }, // ZO
    { -0.4,  0.0,  0.4,  0.6,  0.8 }, // PS
    {  0.0,  0.4,  0.6,  0.8,  1.0 }  // PB
};

NocHybridPDI::NocHybridPDI(float kpd_scale, float ki)
    : _kpd_scale(kpd_scale), _ki(ki),
      _minOutput(-255), _maxOutput(255),
      _dt(10), _integral(0), _lastError(0), _lastTime(0) {
    _fuzzy.setInputRange(-100, 100);
}

void NocHybridPDI::setOutputLimits(float min, float max) {
    _minOutput = min;
    _maxOutput = max;
}

void NocHybridPDI::setSampleTime(int dt_ms) {
    if (dt_ms > 0) _dt = dt_ms;
}

void NocHybridPDI::setInputRange(float min, float max) {
    _fuzzy.setInputRange(min, max);
}

float NocHybridPDI::compute(float target, float current) {
    unsigned long now = millis();
    unsigned long timeChange = (now - _lastTime);

    if (timeChange >= _dt) {
        float error = target - current;
        float dError = error - _lastError;
        
        // 1. Fuzzy PD Part
        float fuzzyPD = _fuzzy.evaluateRuleBase(error, dError, rulesPD) * _kpd_scale;
        
        // 2. Linear Integral Part
        _integral += _ki * error;
        
        // Anti-windup
        if (_integral > _maxOutput) _integral = _maxOutput;
        else if (_integral < _minOutput) _integral = _minOutput;
        
        float output = fuzzyPD + _integral;
        
        // Final Clamp
        if (output > _maxOutput) output = _maxOutput;
        else if (output < _minOutput) output = _minOutput;
        
        _lastError = error;
        _lastTime = now;
        
        return output;
    }
    
    return 0; // Or return last output
}
