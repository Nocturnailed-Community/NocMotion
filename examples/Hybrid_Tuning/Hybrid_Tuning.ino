#include <NocMotion.h>

/**
 * NocMotion: Hybrid Fuzzy-PID Example
 * 
 * This sketch demonstrates the self-tuning capabilities of the 
 * NocHybridPID controller. It adjusts Kp, Ki, and Kd in real-time 
 * based on the system error.
 */

// Initial Gains (Kp, Ki, Kd)
NocHybridPID hybrid(1.0, 0.2, 0.05);

void setup() {
  Serial.begin(115200);
  
  // High sensitivity for simulation
  hybrid.setTuningScales(2.0, 0.5, 0.1); 
  
  Serial.println("Target,Current,Kp,Ki,Kd");
}

void loop() {
  // Simulator state
  static float currentSpeed = 0;
  static float targetSpeed = 200.0;
  
  // Periodic target change to test adaptation
  if (millis() % 10000 < 50) targetSpeed = (targetSpeed == 200) ? 50 : 200;

  // Compute output with Hybrid Auto-Tuning
  float output = hybrid.compute(targetSpeed, currentSpeed);
  
  // Simulate system with inertia and noise
  currentSpeed += (output * 0.05) + ((random(0, 10) - 5) * 0.1);
  currentSpeed *= 0.99; // Drag/Inertia
  
  // Serial Plotter Output
  Serial.print(targetSpeed); Serial.print(",");
  Serial.print(currentSpeed); Serial.print(",");
  Serial.print(hybrid.getKp()); Serial.print(",");
  Serial.print(hybrid.getKi()); Serial.print(",");
  Serial.println(hybrid.getKd());
  
  delay(20);
}
