#include <NocMotion.h>

// PID parameters (Kp, Ki, Kd)
NocPID controller(1.5, 0.1, 0.05);

void setup() {
  Serial.begin(115200);
  
  // Configure controller
  controller.setOutputLimits(-255, 255);
  controller.setSampleTime(20);
}

void loop() {
  // Simulator: In real use, this would be an encoder read
  static float currentPos = 0;
  float targetPos = 100.0;
  
  // Compute PID output
  float output = controller.compute(targetPos, currentPos);
  
  // Apply output (simulate motor physics)
  currentPos += (output * 0.01); 
  
  // Serial Plotter Output
  Serial.print("Target:");
  Serial.print(targetPos);
  Serial.print(",");
  Serial.print("Current:");
  Serial.print(currentPos);
  Serial.print(",");
  Serial.print("Output:");
  Serial.println(output);
  
  delay(20);
}
