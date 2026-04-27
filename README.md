# 🎵 Gesture Controlled MP3 Player using Arduino

## 📌 Overview

This project is a **gesture-controlled music player** built using Arduino.
It allows users to control music playback using hand movements detected by an MPU6050 sensor.

The system uses:

* Arduino as the controller
* MPU6050 for gesture detection
* DFPlayer Mini for audio playback
* Speaker for sound output

---

## 🚀 Features

* 🎮 Gesture-based control (no buttons required)
* ⏭️ Next song (tilt right)
* ⏮️ Previous song (tilt left)
* ⏯️ Play/Pause (tilt up)
* 🔊 Volume control via serial commands
* 🧠 Debounce + filtering for stable gesture detection
* 📟 Debug output for calibration

---

## 🧰 Components Used

* Arduino Uno
* DFPlayer Mini MP3 Module
* MPU6050 Accelerometer & Gyroscope
* Speaker (3W recommended)
* Jumper wires
* Breadboard
* SD Card (FAT32 formatted)

---

## 🔌 Circuit Connections

### 📡 MPU6050 (I2C)

* VCC → 3.3V
* GND → GND
* SDA → A4
* SCL → A5

### 🎵 DFPlayer Mini

* VCC → 5V
* GND → GND
* TX → Pin 10 (Arduino RX)
* RX → Pin 11 (Arduino TX)

### 🔊 Speaker

* SPK_1 → Speaker +
* SPK_2 → Speaker -

---

## 📁 SD Card Setup

Format SD card as **FAT32** and create folder:

```
/mp3/
```

Add songs like:

```
/mp3/0001.mp3
/mp3/0002.mp3
/mp3/0003.mp3
```

---

## 🧠 Working Principle

1. MPU6050 detects tilt (X and Y axis)
2. Arduino processes gesture using thresholds
3. Based on gesture:

   * RIGHT → Next song
   * LEFT → Previous song
   * UP → Play/Pause
4. DFPlayer executes command and plays audio

---

## 🎮 Gesture Mapping

| Gesture    | Action        |
| ---------- | ------------- |
| Tilt Right | Next Song     |
| Tilt Left  | Previous Song |
| Tilt Up    | Play/Pause    |

---

## ⚙️ Configuration

You can tune sensitivity in code:

```cpp
RIGHT_TILT_THRESHOLD = 14000;
LEFT_TILT_THRESHOLD  = -14000;
UP_TILT_THRESHOLD    = 16000;
```

Dead zone:

```cpp
NEUTRAL_ZONE = 3000;
```

Debounce time:

```cpp
GESTURE_DEBOUNCE_MS = 1000;
```

---

## 🧪 Debugging

Open Serial Monitor (9600 baud):

You’ll see:

```
Accel - X:15000 Y:2000 [GESTURE] Status: Playing
```

Use this to:

* calibrate gestures
* adjust thresholds


---

## 💡 Future Improvements

* Add OLED display for UI
* Add Bluetooth control
* Add gesture-based volume
* Add shuffle mode (shake detection)
* Build portable battery-powered version

---

## 🏁 Conclusion

This project demonstrates how motion sensors and embedded systems can be combined to create an intuitive and modern user interface using gestures.

---

## 👨‍💻 Author

Developed as part of an embedded systems learning project.

---
