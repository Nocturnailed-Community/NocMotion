#include "NocHybridPID.h"

// Rule Bases derived from standard Fuzzy-PID tuning literature
// Rows: Error (NB, NS, ZO, PS, PB)
// Cols: Delta Error (NB, NS, ZO, PS, PB)

const float NocHybridPID::rulesKp[5][5] = {
    { 0.4,  0.4,  0.3,  0.2,  0.0 }, // NB
    { 0.4,  0.3,  0.2,  0.1, -0.1 }, // NS
    { 0.3,  0.2,  0.1, -0.1, -0.2 }, // ZO
    { 0.2,  0.1, -0.1, -0.3, -0.4 }, // PS
    { 0.0, -0.1, -0.2, -0.4, -0.4 }  // PB
};

const float NocHybridPID::rulesKi[5][5] = {
    { 0.0,  0.0,  0.1,  0.1,  0.1 }, // NB
    { 0.0,  0.1,  0.1,  0.1,  0.2 }, // NS
    { 0.1,  0.1,  0.2,  0.2,  0.3 }, // ZO
    { 0.1,  0.1,  0.2,  0.3,  0.3 }, // PS
    { 0.1,  0.2,  0.3,  0.3,  0.4 }  // PB
};

const float NocHybridPID::rulesKd[5][5] = {
    { 0.1,  0.1,  0.0, -0.1, -0.2 }, // NB
    { 0.1,  0.0, -0.1, -0.2, -0.2 }, // NS
    { 0.0, -0.1, -0.2, -0.2, -0.3 }, // ZO
    { -0.1, -0.2, -0.2, -0.3, -0.4 }, // PS
    { -0.2, -0.2, -0.3, -0.4, -0.4 }  // PB
};

// 7x7 High-Precision Rules (ScienceDirect 2024 - Nethaji et al.)
// Labels: NB, NM, NS, ZO, PS, PM, PB
const float NocHybridPID::rulesKp7x7[7][7] = {
    { 0.4, 0.4, 0.3, 0.3, 0.2, 0.1, 0.0 }, // NB
    { 0.4, 0.3, 0.3, 0.2, 0.1, 0.0,-0.1 }, // NM
    { 0.3, 0.3, 0.2, 0.1, 0.0,-0.1,-0.2 }, // NS
    { 0.3, 0.2, 0.1, 0.0,-0.1,-0.2,-0.3 }, // ZO
    { 0.2, 0.1, 0.0,-0.1,-0.2,-0.3,-0.3 }, // PS
    { 0.1, 0.0,-0.1,-0.2,-0.3,-0.3,-0.4 }, // PM
    { 0.0,-0.1,-0.2,-0.3,-0.3,-0.4,-0.4 }  // PB
};

const float NocHybridPID::rulesKi7x7[7][7] = {
    { 0.0, 0.0, 0.1, 0.1, 0.1, 0.2, 0.2 }, // NB
    { 0.0, 0.1, 0.1, 0.1, 0.2, 0.2, 0.3 }, // NM
    { 0.1, 0.1, 0.1, 0.2, 0.2, 0.3, 0.3 }, // NS
    { 0.1, 0.1, 0.2, 0.2, 0.3, 0.3, 0.4 }, // ZO
    { 0.1, 0.2, 0.2, 0.3, 0.3, 0.4, 0.4 }, // PS
    { 0.2, 0.2, 0.3, 0.3, 0.4, 0.4, 0.5 }, // PM
    { 0.2, 0.3, 0.3, 0.4, 0.4, 0.5, 0.5 }  // PB
};

const float NocHybridPID::rulesKd7x7[7][7] = {
    { 0.2, 0.1, 0.1, 0.0,-0.1,-0.1,-0.2 }, // NB
    { 0.1, 0.1, 0.0,-0.1,-0.1,-0.2,-0.2 }, // NM
    { 0.1, 0.0,-0.1,-0.1,-0.2,-0.2,-0.3 }, // NS
    { 0.0,-0.1,-0.1,-0.2,-0.2,-0.3,-0.3 }, // ZO
    { -0.1,-0.1,-0.2,-0.2,-0.3,-0.3,-0.4 }, // PS
    { -0.1,-0.2,-0.2,-0.3,-0.3,-0.4,-0.4 }, // PM
    { -0.2,-0.2,-0.3,-0.3,-0.4,-0.4,-0.5 }  // PB
};

NocHybridPID::NocHybridPID(float kp_base, float ki_base, float kd_base)
    : _pid(kp_base, ki_base, kd_base), _is7x7(false),
      _kp_base(kp_base), _ki_base(ki_base), _kd_base(kd_base),
      _scaleP(1.0), _scaleI(1.0), _scaleD(1.0),
      _lastError(0) {
    _fuzzy.setInputRange(-100, 100);
}

void NocHybridPID::setTuningScales(float scaleP, float scaleI, float scaleD) {
    _scaleP = scaleP;
    _scaleI = scaleI;
    _scaleD = scaleD;
}

float NocHybridPID::compute(float target, float current) {
    float error = target - current;
    float dError = error - _lastError;
    
    float adjP, adjI, adjD;

    if (_is7x7) {
        // High Precision (Heliyon 2024 method)
        adjP = _fuzzy.evaluateRuleBase7x7(error, dError, rulesKp7x7) * _scaleP;
        adjI = _fuzzy.evaluateRuleBase7x7(error, dError, rulesKi7x7) * _scaleI;
        adjD = _fuzzy.evaluateRuleBase7x7(error, dError, rulesKd7x7) * _scaleD;
    } else {
        // Standard (5x5)
        adjP = _fuzzy.evaluateRuleBase(error, dError, rulesKp) * _scaleP;
        adjI = _fuzzy.evaluateRuleBase(error, dError, rulesKi) * _scaleI;
        adjD = _fuzzy.evaluateRuleBase(error, dError, rulesKd) * _scaleD;
    }
    
    // Apply online tuning
    _pid.setTunings(_kp_base + adjP, _ki_base + adjI, _kd_base + adjD);
    
    _lastError = error;
    
    return _pid.compute(target, current);
}
