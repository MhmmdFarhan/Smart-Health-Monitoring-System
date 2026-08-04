# Smart Health Monitoring System

## 📖 Deskripsi

Smart Health Monitoring System merupakan simulasi sistem pemantauan kesehatan berbasis ESP32 menggunakan Wokwi. Sistem ini mensimulasikan pembacaan data kesehatan pengguna dan mengirimkan data tersebut ke ThingsBoard melalui protokol MQTT sehingga dapat dipantau secara real-time.

Proyek ini dibuat sebagai media pembelajaran Internet of Things (IoT), komunikasi MQTT, serta integrasi perangkat IoT dengan platform cloud.

---

## ✨ Fitur

- Monitoring Heart Rate (BPM)
- Monitoring SpO₂
- Monitoring jumlah langkah (Step Counter)
- Menampilkan data pada OLED Display
- Mengirim telemetry ke ThingsBoard
- Komunikasi menggunakan MQTT

---

## 🛠 Teknologi

- ESP32
- Arduino Framework
- MQTT
- ThingsBoard
- Wokwi Simulator

---

## 📦 Library

- WiFi
- PubSubClient
- ArduinoJson
- Wire
- Adafruit_GFX
- Adafruit_SSD1306

---

## 📁 Struktur Project

```
.
├── sketch.ino
├── diagram.json
├── libraries.txt
└── README.md
```

---

## ▶ Cara Menjalankan

1. Download seluruh project.
2. Import project ke Wokwi.
3. Masukkan Access Token ThingsBoard.
4. Jalankan simulasi.
5. Data akan dikirim ke dashboard ThingsBoard melalui MQTT.

---

## 🎯 Tujuan

Proyek ini dibuat untuk mempelajari implementasi IoT menggunakan ESP32, MQTT, dan ThingsBoard pada lingkungan simulasi Wokwi.

---

Link wokwi: https://wokwi.com/projects/469419148363375617

## 👨‍💻 Author

Muhammad Farhan
Universitas Al Azhar Indonesia
Program Studi Informatika