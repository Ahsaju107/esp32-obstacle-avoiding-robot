/**
 * @file esp32_obstacle_avoiding_robot.ino
 * @brief Firmware Robot Car Penghindar Rintangan berbasis ESP32 DevKit V1
 * @details Menggunakan L298N motor driver, sensor ultrasonik HC-SR04,
 *          dua bumper micro-switch, layar OLED 0.96" SSD1306 (I2C), dan passive buzzer.
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Konfigurasi Pin Motor Driver (L298N)
constexpr int ENA = 25, IN1 = 26, IN2 = 27; // Motor Kiri
constexpr int ENB = 33, IN3 = 14, IN4 = 13; // Motor Kanan

// Konfigurasi Pin Sensor & Aktuator
constexpr int TRIG   = 5;  // HC-SR04 Trigger
constexpr int ECHO   = 18; // HC-SR04 Echo (melalui voltage divider 1k / 2k: 5V -> 3.3V)
constexpr int BUMP_L = 23; // Bumper Kiri (Active LOW)
constexpr int BUMP_R = 19; // Bumper Kanan (Active LOW)
constexpr int BUZZER = 4;  // Passive Buzzer

// Parameter Navigasi
constexpr int STOP_CM = 30;  // Jarak ambang batas berhenti (cm)
constexpr int SPEED   = 200; // Kecepatan maju default (0 - 255)

// Inisialisasi OLED 128x64 I2C (SDA=21, SCL=22)
Adafruit_SSD1306 display(128, 64, &Wire, -1);

/**
 * @brief Mengendalikan kecepatan dan arah kedua motor DC.
 * @param left  Kecepatan motor kiri (-255 s/d 255). Negatif = mundur.
 * @param right Kecepatan motor kanan (-255 s/d 255). Negatif = mundur.
 */
void drive(int left, int right) {
  left  = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  digitalWrite(IN1, left > 0 ? HIGH : LOW);
  digitalWrite(IN2, left < 0 ? HIGH : LOW);
  digitalWrite(IN3, right > 0 ? HIGH : LOW);
  digitalWrite(IN4, right < 0 ? HIGH : LOW);

  analogWrite(ENA, abs(left));
  analogWrite(ENB, abs(right));
}

/**
 * @brief Membaca jarak rintangan di depan menggunakan sensor HC-SR04.
 * @return Jarak dalam sentimeter (cm). Mengembalikan 400 jika di luar jangkauan.
 */
long readCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long us = pulseIn(ECHO, HIGH, 30000); // Timeout 30ms (~5 meter)
  if (us == 0) return 400;              // Tidak ada objek dalam jangkauan
  return us / 58;
}

/**
 * @brief Menampilkan status robot dan pembacaan jarak pada layar OLED.
 */
void show(const char *what, long cm) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(what);

  display.setTextSize(2);
  display.setCursor(0, 24);
  display.print(cm);
  display.println(" cm");
  display.display();
}

/**
 * @brief Berputar di tempat sejenak, berhenti, lalu mengukur jarak di arah tersebut.
 * @param dir Arah putar (1 = kanan, -1 = kiri).
 * @param ms  Durasi putaran dalam milidetik.
 * @return Jarak terukur dalam cm.
 */
long peek(int dir, int ms) {
  drive(dir * 170, -dir * 170);
  delay(ms);
  drive(0, 0);
  delay(60);
  return readCm();
}

void setup() {
  Serial.begin(115200);

  // Inisialisasi pin motor
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  // Inisialisasi pin sensor & buzzer
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUMP_L, INPUT_PULLUP);
  pinMode(BUMP_R, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  // Inisialisasi OLED SSD1306 pada alamat I2C 0x3C
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Gagal menginisialisasi OLED SSD1306!");
  } else {
    display.setTextColor(SSD1306_WHITE);
    show("Ready", 0);
  }
  delay(300);
}

void loop() {
  long cm = readCm();
  bool bumped = (digitalRead(BUMP_L) == LOW) || (digitalRead(BUMP_R) == LOW);

  Serial.print("Ahead: ");
  Serial.print(cm);
  Serial.println(" cm");

  // Jalur aman: maju lurus
  if (cm > STOP_CM && !bumped) {
    drive(SPEED, SPEED);
    show("Driving", cm);
    delay(40);
    return;
  }

  // Terdeteksi rintangan atau benturan: berhenti, bunyikan buzzer, lalu mundur
  drive(0, 0);
  tone(BUZZER, bumped ? 900 : 1800, 150);
  show(bumped ? "Bump!" : "Blocked", cm);

  drive(-170, -170);
  delay(bumped ? 450 : 250);

  // Pindai arah kanan, lalu kiri, dan pilih jalur yang lebih lega
  long right = peek(1, 260);
  long left  = peek(-1, 520); // Putar balik melewati tengah ke arah kiri

  Serial.print("Left ");
  Serial.print(left);
  Serial.print(" cm, right ");
  Serial.print(right);
  Serial.println(" cm");

  if (right > left) {
    show("Going right", right);
    peek(1, 520); // Putar kembali ke arah kanan
  } else {
    show("Going left", left);
  }
}