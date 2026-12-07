# PROJECT REPORT: SMART POSTURE ALERT SYSTEM

**Submitted by:** Kovardha S | **Program:** B.Tech Electronics Engineering (VLSI Design and Technology), VIT Chennai

---

### 1. Objective

To build a compact, low-cost wearable device using an **ESP32-WROOM-32** and **MPU-6050** IMU that detects prolonged slouching and alerts the user via local vibration feedback and **Blynk IoT** mobile notifications.

---

### 2. Hardware & Pinout

* **Microcontroller:** ESP32-WROOM-32
* **Sensor:** MPU-6050 6-Axis Accelerometer & Gyroscope (I2C Address: `0x68`)
* **Actuator:** Mini Vibration Motor

| Component Pin | ESP32 Pin | Function |
| --- | --- | --- |
| MPU-6050 `VCC` / `GND` | `3V3` / `GND` | Power supply |
| MPU-6050 `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | I2C communication |
| Vibration Motor `+` / `-` | `GPIO 25` / `GND` | Haptic alert output |

---

### 3. Working Principle

1. **Calibration:** Captures the user's upright posture angle ($\theta_{\text{baseline}}$) at startup.
2. **Tilt Calculation:** Computes real-time forward slouch angle from accelerometer axes:

$$\theta_{\text{pitch}} = \arctan2\left(-a_x, \sqrt{a_y^2 + a_z^2}\right) \times \frac{180}{\pi}$$


3. **Smart Alert Logic:**
* **Threshold:** Triggers when deviation $\Delta\theta > 20.0^\circ$.
* **30-Second Filter:** Uses a non-blocking `millis()` timer so brief movements under 30 seconds do not cause false alerts.
* **Dual Alert:** If slouching lasts $\ge 30\text{ s}$, **GPIO 25** vibrates and Blynk sends a `posture_alert` push notification. Resets automatically once upright posture is restored.



---

### 4. Results & Conclusion

* **Verification:** Confirmed I2C sensor communication at `0x68`, accurate tilt detection at the $20.0^\circ$ limit, and zero false alarms during short movements.
* **Future Scope:** Add gyroscope sensor fusion (Kalman filter) for walking accuracy and migrate to a custom 2-layer PCB with BLE low-power sleep mode.
