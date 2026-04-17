#include <NocMotion.h>

/**
 * NocMotion: Smooth Position Control (Pure Fuzzy)
 * 
 * Demonstrates the use of the Fuzzy Logic engine standalone
 * for smooth movements without the abrupt nature of PID.
 * This is useful for delicate robotic arms or cameras.
 */

NocFuzzy fuzzyEngine;

// Rule base for Output Speed (Negative, Small, Zero, Small, Positive)
// Based on Error (NB, NS, ZO, PS, PB) and Change of Error (NB..PB)
// Simplified 1D rule base for easy demonstration
float posRules[5][5] = {
  {-200, -150, -100, -50,   0}, // NB
  {-150, -100,  -50,   0,  50}, // NS
  {-100,  -50,    0,  50, 100}, // ZO
  { -50,    0,   50, 100, 150}, // PS
  {   0,   50,  100, 150, 200}  // PB
};

void setup() {
  Serial.begin(115200);
  fuzzyEngine.setInputRange(-180, 180); // e.g., Degrees
}

void loop() {
  static float currentPos = 0;
  static float lastPos = 0;
  float targetPos = 90.0;
  
  float error = targetPos - currentPos;
  float dError = error - (targetPos - lastPos);

  // Evaluate fuzzy logic
  float speedOutput = fuzzyEngine.evaluateRuleBase(error, dError, posRules);
  
  // Apply speed
  lastPos = currentPos;
  currentPos += (speedOutput * 0.01);
  
  Serial.print("Target:90,Current:");
  Serial.println(currentPos);
  
  delay(10);
}
