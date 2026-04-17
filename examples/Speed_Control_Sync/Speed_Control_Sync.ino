#include <NocMotion.h>

/**
 * NocMotion: Dual Motor Speed Synchronization
 * Reference: Diono et al. (2025) - Jurnal Integrasi
 * 
 * This example shows how to use two Fuzzy-PID controllers to keep
 * two DC motors synchronized in speed, even with different loads.
 */

// Motors with their own Hybrid Fuzzy-PID controllers
NocHybridPID motorA(1.5, 0.2, 0.05);
NocHybridPID motorB(1.5, 0.2, 0.05);

void setup() {
  Serial.begin(115200);
  
  // Set different scaling if necessary
  motorA.setTuningScales(1.0, 0.1, 0.05);
  motorB.setTuningScales(1.0, 0.1, 0.05);
}

void loop() {
  float targetSpeed = 180.0;
  
  // Simulated speeds (with random disturbances to simulate load)
  static float speedA = 0;
  static float speedB = 0;
  
  // Motor B has more "load" / friction
  float loadA = 0.98; 
  float loadB = 0.95; 

  // Compute outputs
  float outA = motorA.compute(targetSpeed, speedA);
  float outB = motorB.compute(targetSpeed, speedB);
  
  // Update simulated speeds
  speedA = (speedA + (outA * 0.05)) * loadA + (random(-2, 2) * 0.1);
  speedB = (speedB + (outB * 0.05)) * loadB + (random(-2, 2) * 0.1);

  // Serial Monitor: View synchronization
  Serial.print("Target:"); Serial.print(targetSpeed); Serial.print(",");
  Serial.print("MotorA:"); Serial.print(speedA); Serial.print(",");
  Serial.print("MotorB:"); Serial.println(speedB);
  
  delay(20);
}
