#include <NocMotion.h>

/**
 * NocMotion: Hybrid Fuzzy PD + Integral Control
 * Reference: Cabral et al. (2024) - ScienceDirect
 * 
 * This example demonstrates the Hybrid PDI structure which 
 * uses Fuzzy Logic for PD adaptation and a linear Integrator
 * to guarantee zero steady-state error.
 */

// PDI Parameters: PD Scaling=2.0, Integral gain=0.05
NocHybridPDI controller(2.0, 0.05);

void setup() {
  Serial.begin(115200);
  
  // Set operating range for the motor (e.g. 0-255 PWM)
  controller.setOutputLimits(-255, 255);
  controller.setInputRange(-200, 200);
  
  Serial.println("Target,Current,Output");
}

void loop() {
  static float currentVal = 0;
  static float targetVal = 150.0;
  
  // Simulation: Toggle target every 5 seconds
  if (millis() % 10000 < 50) targetVal = (targetVal == 150) ? 50 : 150;

  // Compute Hybrid PDI output
  float output = controller.compute(targetVal, currentVal);
  
  // Simple simulation of a plant with inertia
  currentVal += (output * 0.04);
  currentVal *= 0.98; // Friction
  
  // Serial Plotter Output
  Serial.print(targetVal); Serial.print(",");
  Serial.print(currentVal); Serial.print(",");
  Serial.println(output);
  
  delay(10);
}
