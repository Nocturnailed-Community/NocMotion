#ifndef NOC_FUZZY_H
#define NOC_FUZZY_H

#include <Arduino.h>

enum FuzzySet { NB, NM, NS, ZO, PS, PM, PB };

class NocFuzzy {
public:
    NocFuzzy();
    
    // Define input error range
    void setInputRange(float min, float max);
    
    // Get membership value for a specific set given a value
    float getMembership(float val, FuzzySet set, bool is7x7 = false);
    
    // 5x5 Rule table interface
    float evaluateRuleBase(float e, float ce, const float rules[5][5]);

    // 7x7 Rule table interface (New from ScienceDirect 2024 paper)
    float evaluateRuleBase7x7(float e, float ce, const float rules[7][7]);

private:
    float _min, _max;
    float _center5[5]; 
    float _center7[7];
    
    void calculateCenters();
};

#endif
