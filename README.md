
# Water Tank Level Monitoring System (Ultrasonic + Solar + Battery + Arduino)

A smart, energy‑efficient **water‑tank monitoring system** powered by **solar + battery** and measured using **ultrasonic sensing**.  
This system works for tanks of **175 cm height**, provides real‑time percentage output, and triggers buzzer alerts when water is low.

---

## 🚀 Features

- ⚡ Solar + Battery Powered  
- 📏 Ultrasonic accuracy (HC‑SR04)  
- 🔔 Low‑level Buzzer Alerts  
- ♻️ Continuous 24×7 operation  
- 🔋 Battery‑charge–safe design  
- 🧠 Customizable thresholds  
- 🔧 Easy installation  
- 🌐 Serial monitoring

---

## 📌 Badges

![Arduino](https://img.shields.io/badge/Arduino-Compatible-blue)
![ESP32](https://img.shields.io/badge/ESP32-Supported-orange)
![Power](https://img.shields.io/badge/Solar_Powered-Yes-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![Status](https://img.shields.io/badge/Project-Active-brightgreen)

---

## 🧱 System Block Flow

```
Solar Panel
      ↓
Solar Charge Controller
      ↓
12V Battery
      ↓
5V Buck Converter
      ↓
Arduino / ESP Board
      ↓
Ultrasonic Sensor → Water Level % → Buzzer Alert
```

---

## 📚 Documentation

### **1️⃣ Calibration Guide**

1. Measure tank height → set `TANK_HEIGHT` (175 cm default).  
2. Place ultrasonic sensor at the highest stable point above water.  
3. Test empty-tank distance → ensure correct reading.  
4. Fill tank halfway → verify % ≈ 50%.  
5. Adjust calculation formula if tank shape is irregular.

---

### **2️⃣ Troubleshooting**

| Issue | Possible Cause | Fix |
|-------|----------------|------|
| Sensor gives 0 cm | No echo detected | Check TRIG/ECHO wiring |
| Buzzer always ON | Wrong threshold or noise | Add small delay / filter readings |
| Wrong % reading | Wrong tank height | Re‑measure and update code |
| System restarts | Insufficient power | Verify buck converter output |

---

### **3️⃣ FAQ**

**Q. Can I use a different tank height?**  
Yes. Update `TANK_HEIGHT` in code.

**Q. Can it work without solar?**  
Yes. Any stable 5V supply works.

**Q. Is HC‑SR04 waterproof?**  
No. Use JSN‑SR04T for outdoor tanks.

**Q. Does sunlight affect readings?**  
No. Ultrasonic sensing works independently of light.

---

## 🧑‍💻 Code Example

```cpp
#define TRIG 5
#define ECHO 18
#define BUZZER 4

#define TANK_HEIGHT 175
#define LOW_LEVEL 20

long duration;
float distance;
float waterLevel;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.034 / 2;

  if (distance <= 0 || distance > TANK_HEIGHT) {
    Serial.println("Invalid reading...");
    return;
  }

  waterLevel = TANK_HEIGHT - distance;
  float percentage = (waterLevel / TANK_HEIGHT) * 100;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Water Level: ");
  Serial.print(percentage);
  Serial.println(" %");

  digitalWrite(BUZZER, percentage < LOW_LEVEL ? HIGH : LOW);
  delay(1000);
}
```

---

## 📄 License
This project is licensed under the **MIT License**.

---

## 🤝 Contributions
Pull requests and feature additions are welcome.
