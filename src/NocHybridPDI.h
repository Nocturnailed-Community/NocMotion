#ifndef NOC_HYBRID_PDI_H
#define NOC_HYBRID_PDI_H

#include <Arduino.h>
#include "NocFuzzy.h"

/**
 * NocHybridPDI Class
 * Based on Cabral et al. (2024) - ScienceDirect
 * 
 * Implements a Hybrid Fuzzy PD + Linear Integral controller.
 * High performance for reaching targets without steady-state error
 * while maintaining smooth adaptation.
 */
class NocHybridPDI {
public:
    NocHybridPDI(float kpd_scale, float ki);

    void setOutputLimits(float min, float max);
    void setSampleTime(int dt_ms);
    void setInputRange(float min, float max);
    
    float compute(float target, float current);

private:
    NocFuzzy _fuzzy;
    float _kpd_scale; // Scale for the Fuzzy PD result
    float _ki;        // Linear Integral gain
    
    float _minOutput, _maxOutput;
    int _dt;
    
    float _integral;
    float _lastError;
    unsigned long _lastTime;
    
    // Standard 5x5 PD rule table for DC Motor
    static const float rulesPD[5][5];
};

#endif
