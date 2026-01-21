![Traccar](traccar.jpg)

# ESP32‑S3 → Traccar GPS Tracker (SIM7080G + MS32SN4 + BNO080)

## 📡 Projektübersicht

Dieses Repository beschreibt einen **professionellen IoT‑GPS‑Tracker** auf Basis eines **ESP32‑S3**, optimiert für **LTE Cat‑M / NB‑IoT**, mit folgenden fest definierten Komponenten:

- **Mobilfunk:** SIMCom **SIM7080G**
- **GNSS:** Minew **MS32SN4** (u‑blox M10 inside)
- **IMU / Motion:** **BNO080** (Bosch Smart Sensor Hub)

Andere Optionen wurden bewusst entfernt, um eine **klare, reproduzierbare Referenzplattform** zu erhalten.

---

## ✅ Ziel des Projekts

- Referenzdesign für eigene Tracker‑Hardware  
- stabile Traccar‑Integration  
- sehr niedriger Stromverbrauch  
- saubere Sensor‑Abstraktion  
- wartbare Firmware‑Architektur  

Dieses Projekt orientiert sich funktional an kommerziellen Trackern (Teltonika, Queclink, Digital Matter), ist jedoch vollständig **Open Source**.

---

## 🧱 Hardware‑Architektur

```
┌──────────────────────────────┐
│ ESP32‑S3                     │
│                              │
│ ┌────────────┐               │
│ │ SIM7080G   │◄── LTE Cat‑M  │
│ └────────────┘               │
│        │ UART1               │
│                              │
│ ┌────────────┐               │
│ │ MS32SN4    │◄── GNSS UART  │
│ └────────────┘               │
│                              │
│ ┌────────────┐               │
│ │ BNO080     │◄── I²C        │
│ └────────────┘               │
│                              │
│ Battery + Charger + FuelGauge│
└──────────────────────────────┘
```

---

## 🔌 Verwendete Module

### 📡 SIM7080G (LTE Cat‑M / NB‑IoT)

- LTE Cat‑M1
- NB‑IoT
- AT‑Command Interface
- TLS 1.2
- PSM / eDRX
- sehr geringer Idle‑Verbrauch

---

### 🛰️ MS32SN4 GNSS Modul (Minew)

Datasheet:  
https://store.minewsemi.com/wp-content/uploads/2024/03/MS32SN4_Datasheet_EN.pdf

- u‑blox M10 inside
- integrierte Antenne
- UART NMEA 0183
- GPS / Galileo / GLONASS / BeiDou

---

### 🧭 BNO080 IMU

- Accelerometer
- Gyroscope
- Magnetometer
- Sensor‑Fusion im Chip
- Wake‑on‑Motion

---

## 📦 Firmware‑Struktur

```
src/
├── main.cpp
├── modem_sim7080.cpp
├── gnss_ms32sn4.cpp
├── imu_bno080.cpp
├── traccar_client.cpp
├── power_manager.cpp
└── config.h
```

---

## 📡 Traccar Integration

```
https://tracker.example.com/?
  id=esp32s3-001
  &lat=47.3769
  &lon=8.5417
  &timestamp=1700000000000
```

HTTP Antwort:

```
HTTP 200 OK
```

---

## 📊 Übertragene Attribute

| Feld | Beschreibung |
|------|---------------|
| batt | Batterie % |
| vbat | Batteriespannung |
| temp | Temperatur |
| sat | Satelliten |
| hdop | GNSS Genauigkeit |
| motion | Bewegung |
| heading | Richtung |
| speed | Geschwindigkeit |
| counter | Paketnummer |
| status | Gerätestatus |

---

## 🔋 Stromverbrauch (typisch)

| Zustand | Strom |
|------|------|
| Deep Sleep | < 15 µA |
| GNSS aktiv | ~20 mA |
| LTE TX | 300–450 mA |
| Idle | < 1 mA |

---

## 📜 Lizenz

MIT License

---

## 👤 Autor

**Joachim Willner**  
Embedded Systems · IoT · Energy Systems
