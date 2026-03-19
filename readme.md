# 🤖 ESP32 Object Following Robot (Ultrasonic + Servo + L298N)

## 📌 Overview

This project is an **AI-like object-following robot** built using an ESP32, ultrasonic sensor (HC-SR04), servo motor (SG90), and L298N motor driver.
The robot detects an object, maintains a fixed distance (~10 cm), and follows it smoothly using proportional control and target locking.

---

## 🚀 Features

* 🎯 **Target Locking System** (locks object within 25 cm)
* 🔍 **Auto Search Mode** when object is lost
* ⚡ **Smooth Tracking (No Jerky Motion)**
* 🧠 **AI-like Movement using Proportional Control**
* 🔄 **Servo-based Scanning (60°–130° range)**
* 📊 **Serial Debug Output for tuning**

---

## 🧰 Components Used

* ESP32 Development Board
* HC-SR04 Ultrasonic Sensor
* SG90 Servo Motor
* L298N Motor Driver
* 2 × DC Motors
* External Power Supply (7.4V recommended)
* Resistors (1kΩ + 2kΩ for voltage divider)

---

## 🔌 Pin Configuration

### Ultrasonic Sensor

* TRIG → GPIO 32
* ECHO → GPIO 33 (via voltage divider)

### Servo Motor

* Signal → GPIO 25
* VCC → External 5V
* GND → Common Ground

### Motor Driver (L298N)

| L298N | ESP32 |
| ----- | ----- |
| IN1   | 21    |
| IN2   | 22    |
| IN3   | 23    |
| IN4   | 19    |
| ENA   | 5     |
| ENB   | 18    |

---

## ⚙️ How It Works

### 🔍 Search Mode

* Servo sweeps left ↔ right
* Robot rotates to find object

### 🎯 Lock Mode

* Activates when object ≤ 25 cm
* Robot follows smoothly
* Maintains ~10 cm distance

### 🔄 Unlock Condition

* If object > 30 cm → returns to search mode

---

## 🧠 Control Logic

* **Distance Error** → controls forward/backward motion
* **Angle Error** → controls turning
* Uses proportional control (Kd, Ka)

---

## 💻 Setup (PlatformIO)

### 1. platformio.ini

```
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino

lib_deps = 
    madhephaestus/ESP32Servo

monitor_speed = 460800
```

---

## ▶️ Upload & Run

1. Connect ESP32 via USB
2. Build & Upload using PlatformIO
3. Open Serial Monitor (460800 baud)

---

## 📊 Serial Output Example

```
Mode: LOCK | Dist: 12.5 | Servo: 90 | L:30 R:30
Mode: SEARCH | Dist: 80 | Servo: 120 | L:80 R:-80
```

---

## ⚠️ Important Notes

* 🔋 Use **7.4V+ supply for motors **
* ⚡ Always connect **common ground**

---

## 🔧 Tuning

Adjust these values in code:

```
float Kd = 8;   // Speed sensitivity
float Ka = 1.5; // Turning sensitivity
```

---

## 🚀 Future Improvements

* PID Control for ultra-smooth motion
* Bluetooth manual override
* Camera-based AI tracking
* Obstacle avoidance integration

---

## 🙌 Author

Built for learning robotics, control systems, and embedded AI behavior using ESP32.
