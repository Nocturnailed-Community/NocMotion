# NocMotion

[![Arduino Library](https://img.shields.io/badge/Arduino-Library-blue.svg)](https://www.arduino.cc/en/Reference/Libraries)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

**NocMotion** is a modern, high-performance C++ library for DC motor optimization using **PID**, **Fuzzy Logic**, and **Hybrid Fuzzy-PID (Self-Tuning)** methods. Designed for Arduino and ESP32, it brings academic-grade control theory to any robotics project.

Developed as part of the **Noc Lab** ecosystem, this library allows users to switch between classic precision (PID), smooth adaptation (Fuzzy), and the ultimate stability of real-time parameter tuning (Hybrid).

---

## 🚀 Key Features

- **Standard PID:** Robust implementation with Anti-Windup and Derivative filtering.
- **Fuzzy Logic Engine:** Lightweight Mamdani-style inference for smooth, overshoot-free movement.
- **Hybrid Fuzzy-PID:** Real-time online tuning of $K_p$, $K_i$, and $K_d$ parameters using 5x5 (Standard) or 7x7 (High-Precision) rule bases.
- **NEW: Hybrid Fuzzy PD + I:** Combines Nonlinear Fuzzy PD control for adaptation with Linear Integration for zero steady-state error.
- **Auto-Tuning Ready:** Simplifies the trial-and-error process by adapting to different surfaces and loads.
- **Architecture Agnostic:** Optimized for AVR (Arduino Uno/Mega) and high-speed ESP32/ESP8266.

---

## 📚 Academic References & Support

This library is built upon research from the following international journals and technical literature:

1.  **Nethaji G, Kathirvelan J (2024)**.  
    *"Performance comparison between PID and Fuzzy logic controllers for the hardware implementation of traditional high voltage DC-DC boost converter"*.  
    **Heliyon**. [Link: ScienceDirect](https://www.sciencedirect.com/science/article/pii/S2405844024127818)  

2.  **Cabral I. M., Pereira J. S., & Ribeiro J. B. (2024)**.  
    *"Performance evaluation of PID and Fuzzy Logic controllers for residential ORC-based cogeneration systems"*.  
    **Energy Conversion and Management: X**. [Link: ScienceDirect](https://www.sciencedirect.com/science/article/pii/S2590174524001004)

---

## 🛠️ Installation

### Manual Installation
1. Download this repository as a `.zip` file.
2. In the Arduino IDE, go to **Sketch -> Include Library -> Add .ZIP Library...**.
3. Select the downloaded file.

---

## 💻 Basic Usage

### Hybrid Fuzzy-PID (Recommended)
```cpp
#include <NocMotion.h>

// Initial gains: Kp=2.0, Ki=0.5, Kd=0.1
NocHybridPID motor(2.0, 0.5, 0.1);

void setup() {
  Serial.begin(115200);
}

void loop() {
  float currentSpeed = readEncoder();
  float targetSpeed = 150.0;
  
  // Computes output with real-time tuning
  float output = motor.compute(targetSpeed, currentSpeed);
  
  analogWrite(PWM_PIN, output);
  delay(10);
}
```

---

## 👥 Creator & Community

- **Creator:** [Muhammad Ikhwan Fathulloh](https://github.com/Muhammad-Ikhwan-Fathulloh)
- **Maintainer:** [Nocturnailed Community](https://github.com/Nocturnailed-Community)
- **Email:** ikhwan@nocturnailed.com

---

## 📄 License
This library is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
