/**
 * @file smart_posture_monitor.ino
 * @brief Real-Time Wearable Posture Monitoring & Haptic Alert System
 * @author Kovardha S (B.Tech Electronics Engineering - VLSI Design & Technology, VIT Chennai)
 * @hardware ESP32-WROOM-32, MPU-6050 6-Axis IMU, Mini Vibration Motor
 */

// --- Blynk IoT Template Configuration (Replace with your own credentials) ---
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "POSTURE ALERT SYSTEM"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>

// --- Wi-Fi Credentials (Keep private before pushing to GitHub) ---
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";

// --- Hardware Pin Definitions ---
constexpr uint8_t MOTOR_PIN = 25;  // Active-high haptic vibration motor output
constexpr uint8_t I2C_SDA   = 21;  // MPU-6050 SDA
constexpr uint8_t I2C_SCL   = 22;  // MPU-6050 SCL

// --- Posture Detection Parameters ---
constexpr float         SLOUCH_THRESHOLD_DEG = 20.0f;   // Max allowed deviation from baseline (degrees)
constexpr unsigned long SLOUCH_DELAY_MS      = 30000UL; // 30-second persistence window to ignore brief bends
constexpr uint8_t       CALIBRATION_SAMPLES  = 50;      // Number of samples averaged at startup

// --- Global Objects & State Variables ---
Adafruit_MPU6050 mpu;

float baselinePitch        = 0.0f;
unsigned long slouchStart  = 0;
bool isSlouching           = false;
bool alertTriggered        = false;

/**
 * @brief Computes sagittal pitch inclination angle (in degrees) from accelerometer data.
 */
float readPitchAngle() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  float ax = accel.acceleration.x;
  float ay = accel.acceleration.y;
  float az = accel.acceleration.z;

  return atan2(-ax, sqrt(ay * ay + az * az)) * (180.0f / PI);
}

/**
 * @brief Averages initial readings at startup to establish upright reference posture.
 */
void calibrateBaseline() {
  Serial.println("[INFO] Hold upright posture for baseline calibration...");
  delay(1500);

  float sum = 0.0f;
  for (uint8_t i = 0; i < CALIBRATION_SAMPLES; i++) {
    sum += readPitchAngle();
    delay(20);
  }
  baselinePitch = sum / CALIBRATION_SAMPLES;

  Serial.print("[OK] Baseline Pitch Calibrated: ");
  Serial.print(baselinePitch, 2);
  Serial.println(" deg");
}

void setup() {
  Serial.begin(115200);
  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);

  // Initialize I2C and MPU-6050
  Wire.begin(I2C_SDA, I2C_SCL);
  if (!mpu.begin(0x68)) {
    Serial.println("[ERROR] MPU-6050 not detected at 0x68! Check wiring.");
    while (true) {
      delay(100);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.println("[OK] MPU-6050 initialized.");

  // Calibrate upright reference posture
  calibrateBaseline();

  // Connect to Wi-Fi and Blynk IoT Cloud
  Serial.println("[INFO] Connecting to Blynk IoT...");
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
  Serial.println("[OK] System Active.");
}

void loop() {
  Blynk.run();

  float currentPitch = readPitchAngle();
  float deviation    = fabs(currentPitch - baselinePitch);

  if (deviation > SLOUCH_THRESHOLD_DEG) {
    // Start persistence timer when slouching begins
    if (!isSlouching) {
      isSlouching = true;
      slouchStart = millis();
      Serial.println("[WARN] Slouch threshold exceeded. Starting 30s timer...");
    }

    // Trigger local haptic alert and cloud notification if sustained >= 30s
    if (!alertTriggered && (millis() - slouchStart >= SLOUCH_DELAY_MS)) {
      alertTriggered = true;
      digitalWrite(MOTOR_PIN, HIGH);
      Blynk.logEvent("posture_alert", "Sustained slouching detected (>20 deg for 30s). Sit upright!");
      Serial.println("[ALERT] Haptic motor ON & Blynk notification sent.");
    }
  } else {
    // Posture restored: reset state machine and turn off haptic feedback
    if (isSlouching || alertTriggered) {
      digitalWrite(MOTOR_PIN, LOW);
      isSlouching    = false;
      alertTriggered = false;
      slouchStart    = 0;
      Serial.println("[OK] Upright posture restored. Alert reset.");
    }
  }

  // Telemetry debug output every 500 ms
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    Serial.print("Pitch: ");
    Serial.print(currentPitch, 1);
    Serial.print(" deg | Deviation: ");
    Serial.print(deviation, 1);
    Serial.println(" deg");
  }
}
