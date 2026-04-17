# NocMotion

[![Arduino Library](https://img.shields.io/badge/Arduino-Library-blue.svg)](https://www.arduino.cc/en/Reference/Libraries)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

**NocMotion** adalah pustaka C++ modern dan performa tinggi untuk optimasi motor DC menggunakan metode **PID**, **Fuzzy Logic**, dan **Hybrid Fuzzy-PID (Self-Tuning)**. Dirancang untuk Arduino dan ESP32, pustaka ini membawa teori kontrol tingkat akademik ke dalam proyek robotika Anda.

Dikembangkan sebagai bagian dari ekosistem **Noc Lab**, pustaka ini memungkinkan pengguna untuk beralih antara presisi klasik (PID), adaptasi halus (Fuzzy), dan stabilitas maksimal lewat penalaan parameter waktu nyata (Hybrid).

---

## 🚀 Fitur Utama

- **Standard PID:** Implementasi kokoh dengan Anti-Windup dan pemfilteran derivatif.
- **Fuzzy Logic Engine:** Mesin inferensi Mamdani yang ringan untuk pergerakan halus tanpa hentakan (overshoot).
- **Hybrid Fuzzy-PID:** Penalaan otomatis online untuk parameter $K_p$, $K_i$, dan $K_d$ menggunakan basis aturan 5x5 (Standar) atau 7x7 (Presisi Tinggi).
- **BARU: Hybrid Fuzzy PD + I:** Menggabungkan kontrol Fuzzy PD Nonlinear untuk adaptasi dengan Integrasi Linear untuk eror tunak nol.
- **Auto-Tuning Ready:** Menyederhanakan proses trial-and-error dengan beradaptasi terhadap beban dan permukaan yang berbeda.
- **Architecture Agnostic:** Dioptimalkan untuk AVR (Arduino Uno/Mega) serta ESP32/ESP8266 berkecepatan tinggi.

---

## 📚 Referensi Akademik

Pustaka ini dibangun berdasarkan riset dari jurnal internasional dan literatur teknis berikut:

1.  **Nethaji G, Kathirvelan J (2024)**.  
    *"Performance comparison between PID and Fuzzy logic controllers for the hardware implementation of traditional high voltage DC-DC boost converter"*.  
    **Heliyon**. [Link: ScienceDirect](https://www.sciencedirect.com/science/article/pii/S2405844024127818)  

2.  **Cabral I. M., Pereira J. S., & Ribeiro J. B. (2024)**.  
    *"Performance evaluation of PID and Fuzzy Logic controllers for residential ORC-based cogeneration systems"*.  
    **Energy Conversion and Management: X**. [Link: ScienceDirect](https://www.sciencedirect.com/science/article/pii/S2590174524001004)

---

## 🛠️ Instalasi

### Instalasi Manual
1. Unduh repositori ini sebagai file `.zip`.
2. Di Arduino IDE, buka **Sketch -> Include Library -> Add .ZIP Library...**.
3. Pilih file yang telah diunduh.

---

## 💻 Penggunaan Dasar

### Hybrid Fuzzy-PID (Direkomendasikan)
```cpp
#include <NocMotion.h>

// Inisialisasi awal: Kp=2.0, Ki=0.5, Kd=0.1
NocHybridPID motor(2.0, 0.5, 0.1);

void setup() {
  Serial.begin(115200);
}

void loop() {
  float currentSpeed = bacaEncoder();
  float targetSpeed = 150.0;
  
  // Menghitung output dengan penalaan waktu nyata
  float output = motor.compute(targetSpeed, currentSpeed);
  
  analogWrite(PWM_PIN, output);
  delay(10);
}
```

---

## 👥 Kreator & Komunitas

- **Kreator:** [Muhammad Ikhwan Fathulloh](https://github.com/Muhammad-Ikhwan-Fathulloh)
- **Maintainer:** [Nocturnailed Community](https://github.com/Nocturnailed-Community)

---

## 📄 Lisensi
Pustaka ini dilisensikan di bawah Lisensi MIT - lihat file [LICENSE](LICENSE) untuk detailnya.
