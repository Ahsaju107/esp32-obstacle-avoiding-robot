# Obstacle-Avoiding Robot Car — ESP32 DevKit V1

[![Platform](https://img.shields.io/badge/Platform-ESP32%20DevKit%20V1-blue.svg)](https://www.espressif.com/)
[![Framework](https://img.shields.io/badge/Framework-Arduino-00979D.svg)](https://www.arduino.cc/)
[![Display](https://img.shields.io/badge/OLED-SSD1306%20128x64-black.svg)](#daftar-komponen-bom)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](#lisensi)

Robot mobil otonom 2WD penghindar rintangan berbasis **ESP32 DevKit V1**. Dilengkapi sensor jarak ultrasonik **HC-SR04**, dua *bumper micro-switch* untuk deteksi benturan fisik, layar **OLED 0.96" SSD1306** sebagai indikator status real-time, serta *passive buzzer* untuk umpan balik audio.

---

## Fitur Utama

- **Deteksi Jarak Otonom:** Mengukur jarak rintangan di depan menggunakan HC-SR04 dengan ambang batas berhenti otomatis pada `30 cm`.
- **Proteksi Benturan Ganda:** Dua *bumper switch* (kiri & kanan) dengan konfigurasi `INPUT_PULLUP` untuk merespons rintangan rendah yang tidak terbaca sonar.
- **Pengambilan Keputusan Arah:** Saat terhalang, robot otomatis mundur, memindai ruang di sisi kanan dan kiri, lalu melanjutkan perjalanan ke arah yang lebih lega.
- **Antarmuka Visual & Audio:** Menampilkan status navigasi (`Driving`, `Blocked`, `Bump!`, `Going left/right`) beserta jarak (cm) di layar OLED, disertai nada peringatan berbeda pada buzzer.

---

## Daftar Komponen (BOM)

| Komponen | Spesifikasi | Qty | Estimasi Harga |
| :--- | :--- | :---: | :---: |
| Mikrokontroler | ESP32 DevKit V1 (30-pin) | 1 | $8.00 |
| Motor Driver | L298N Dual H-Bridge Module | 1 | $3.00 |
| Motor & Roda | TT Gear Motor + 65 mm Wheel | 2 | $7.00 |
| Roda Pendukung | Ball Caster Wheel + Standoffs | 1 | $1.50 |
| Sasis | 2WD Robot Car Chassis Plate (150 × 210 mm) | 1 | $6.00 |
| Sensor Jarak | HC-SR04 Ultrasonic Sensor + Bracket | 1 | $3.00 |
| Sensor Benturan | Bumper Micro Switch with Lever | 2 | $2.00 |
| Layar | 0.96" SSD1306 OLED (128×64, I2C) | 1 | $4.00 |
| Buzzer | Passive Piezo Buzzer 12 mm | 1 | $0.50 |
| Baterai & Sakelar | 2× 18650 Battery Holder (7.4V) + Power Switch | 1 | $3.00 |
| Resistor (Divider) | 1/4W 1 kΩ & 2 kΩ (Proteksi pin ECHO 5V → 3.3V) | 2 | $0.04 |
| Aksesori & Mekanik | Breadboard, kabel jumper, sekrup M3, standoff, dll. | - | ~$30.70 |
| **Estimasi Total** | | | **~$68.74** |

---

## Pemetaan Pin & Pengkabelan (Wiring)

### 1. Pembagi Tegangan HC-SR04 (Wajib untuk ESP32 3.3V)
Karena pin `ECHO` HC-SR04 mengeluarkan logika `5V`, digunakan *voltage divider* agar aman untuk GPIO ESP32 (`3.3V`):
```text
HC-SR04 ECHO (5V) ──[ R1: 1 kΩ ]──┬── ESP32 GPIO 18 (~3.3V)
                                  │
                             [ R2: 2 kΩ ]
                                  │
                                 GND
```

### 2. Tabel Koneksi Lengkap (34 Jalur)
| Modul | Pin Modul | Pin ESP32 / Tujuan |
| :--- | :--- | :--- |
| **Power** | Battery `+` → Switch `IN` / Switch `OUT` | L298N `12V` |
| **Power** | Battery `-` | L298N `GND` & ESP32 `GND` |
| **Power** | L298N `5V` | ESP32 `VIN` |
| **Motor Kiri** | L298N `ENA`, `IN1`, `IN2` | `D25`, `D26`, `D27` |
| **Motor Kanan** | L298N `ENB`, `IN3`, `IN4` | `D33`, `D14`, `D13` |
| **Output Motor** | `OUT1`/`OUT2` (Kiri), `OUT3`/`OUT4` (Kanan) | Left Wheel (`-`/`+`), Right Wheel (`+`/`-`) |
| **OLED SSD1306** | `VCC`, `GND`, `SCL`, `SDA` | `3V3`, `GND`, `D22`, `D21` |
| **HC-SR04** | `VCC`, `GND`, `TRIG`, `ECHO` | `VIN`, `GND`, `D5`, `D18` (via R1/R2) |
| **Bumper Kiri** | `VCC`, `GND`, `OUT` | `3V3`, `GND`, `D23` |
| **Bumper Kanan** | `VCC`, `GND`, `OUT` | `3V3`, `GND`, `D19` |
| **Buzzer** | `+`, `-` | `D4`, `GND` |

---

## Instalasi & Penggunaan

1. Pasang pustaka (*libraries*) berikut melalui **Arduino Library Manager**:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
2. Buka file `esp32_obstacle_avoiding_robot.ino` di **Arduino IDE**.
3. Pilih board: **DOIT ESP32 DEVKIT V1**.
4. Unggah kode ke board ESP32 dan buka **Serial Monitor** (`115200 baud`) untuk melihat log pembacaan jarak secara langsung.

---

## Lisensi

Proyek ini dirilis di bawah lisensi **MIT License**.