#ifndef NOC_HYBRID_PID_H
#define NOC_HYBRID_PID_H

#include <Arduino.h>
#include "NocPID.h"
#include "NocFuzzy.h"

class NocHybridPID {
public:
    // Initial PID gains
    NocHybridPID(float kp_base, float ki_base, float kd_base);
    
    // Limits for the tuning offsets (optional)
    void setTuningScales(float scaleP, float scaleI, float scaleD);
    
    // Toggle 7x7 mode (Heliyon 2024 method)
    void useHighPrecision(bool enable) { _is7x7 = enable; }
    
    // Main calculation method
    float compute(float target, float current);
    
    // Get current adjusted gains
    float getKp() { return _pid.getKp(); }
    float getKi() { return _pid.getKi(); }
    float getKd() { return _pid.getKd(); }

private:
    NocPID _pid;
    NocFuzzy _fuzzy;
    bool _is7x7;
    
    float _kp_base, _ki_base, _kd_base;
    float _scaleP, _scaleI, _scaleD;
    
    float _lastError;
    
    // Default Rule Bases (5x5)
    static const float rulesKp[5][5];
    static const float rulesKi[5][5];
    static const float rulesKd[5][5];

    // High precision Rule Bases (7x7) from ScienceDirect 2024
    static const float rulesKp7x7[7][7];
    static const float rulesKi7x7[7][7];
    static const float rulesKd7x7[7][7];
};

#endif
