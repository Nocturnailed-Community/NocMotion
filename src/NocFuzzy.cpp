#include "NocFuzzy.h"

NocFuzzy::NocFuzzy() : _min(-100), _max(100) {
    calculateCenters();
}

void NocFuzzy::setInputRange(float min, float max) {
    _min = min;
    _max = max;
    calculateCenters();
}

void NocFuzzy::calculateCenters() {
    float range = _max - _min;
    
    // 5x5 Centers
    float step5 = range / 4.0;
    for (int i = 0; i < 5; i++) {
        _center5[i] = _min + (i * step5);
    }

    // 7x7 Centers (NB, NM, NS, ZO, PS, PM, PB)
    float step7 = range / 6.0;
    for (int i = 0; i < 7; i++) {
        _center7[i] = _min + (i * step7);
    }
}

float NocFuzzy::getMembership(float val, FuzzySet set, bool is7x7) {
    int idx = (int)set;
    float c, left, right;
    
    if (is7x7) {
        c = _center7[idx];
        left = (idx > 0) ? _center7[idx-1] : _min - (_max - _min)/6;
        right = (idx < 6) ? _center7[idx+1] : _max + (_max - _min)/6;
    } else {
        // Adjust index for 5x5 (NB, NS, ZO, PS, PB maps to NB, NS, ZO, PS, PB in 5-member set)
        // Note: For 5x5, we use a subset of the enum or assume the user uses the correct subset.
        // Actually, let's keep it simple: 5x5 centers are separate.
        c = _center5[idx];
        left = (idx > 0) ? _center5[idx-1] : _min - (_max - _min)/4;
        right = (idx < 4) ? _center5[idx+1] : _max + (_max - _min)/4;
    }

    if (val <= left || val >= right) return 0;
    if (val == c) return 1.0;
    if (val < c) return (val - left) / (c - left);
    return (right - val) / (right - c);
}

float NocFuzzy::evaluateRuleBase(float e, float ce, const float rules[5][5]) {
    float numerator = 0;
    float denominator = 0;

    for (int i = 0; i < 5; i++) { // e
        // Mapping 5-index to enum subsets (NB=0, NS=2, ZO=3, PS=4, PB=6 in 7x7 logic? No, keep it independent)
        // For 5x5, we just use idx 0, 1, 2, 3, 4
        float mu_e = getMembership(e, (FuzzySet)i, false);
        if (mu_e == 0) continue;

        for (int j = 0; j < 5; j++) { // ce
            float mu_ce = getMembership(ce, (FuzzySet)j, false);
            if (mu_ce == 0) continue;

            float weight = (mu_e < mu_ce) ? mu_e : mu_ce;
            numerator += weight * rules[i][j];
            denominator += weight;
        }
    }

    if (denominator == 0) return 0;
    return numerator / denominator;
}

float NocFuzzy::evaluateRuleBase7x7(float e, float ce, const float rules[7][7]) {
    float numerator = 0;
    float denominator = 0;

    for (int i = 0; i < 7; i++) { // e
        float mu_e = getMembership(e, (FuzzySet)i, true);
        if (mu_e == 0) continue;

        for (int j = 0; j < 7; j++) { // ce
            float mu_ce = getMembership(ce, (FuzzySet)j, true);
            if (mu_ce == 0) continue;

            float weight = (mu_e < mu_ce) ? mu_e : mu_ce;
            numerator += weight * rules[i][j];
            denominator += weight;
        }
    }

    if (denominator == 0) return 0;
    return numerator / denominator;
}
