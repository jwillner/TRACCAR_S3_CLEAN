# FSD.md

# Functional Specification Document  
## ESP32 Traccar-Compatible Tracker

---

## 1. Purpose

Design and implementation of a low-power GPS tracker compatible with Traccar Server.

---

## 2. Scope

- vehicle tracking
- asset tracking
- prototype and series production
- Wi-Fi and LTE Cat-M1

---

## 3. Functional Requirements

### FR-1 Device Identification
- unique string identifier
- configurable in firmware

### FR-2 Position Reporting
- latitude
- longitude
- optional speed & bearing

### FR-3 Communication
- HTTP GET protocol
- Traccar compatible

### FR-4 Server Compatibility
- Traccar ≥ v5.x
- Docker supported

### FR-5 Update Interval
- configurable (default 10 s)

### FR-6 Movement Detection
- simulated or sensor-based

---

## 4. Non-Functional Requirements

| Category | Requirement |
|--------|-------------|
| Reliability | automatic reconnect |
| Latency | <5 s |
| Power | deep sleep capable |
| Security | firewall-based |
| Maintainability | OTA capable |

---

## 5. Hardware Requirements

- ESP32-S3 or equivalent
- GNSS module (optional)
- LTE Cat-M1 modem (optional)
- Li-Ion battery
- voltage measurement

---

## 6. Software Architecture

Modules:

- WiFiManager
- TraccarClient
- PositionEngine
- PowerManager
- GNSSDriver (future)

---

## 7. Regulatory (Preview)

- CE RED
- EN 62368-1
- ETSI EN 301 511
- UN 38.3 (battery)
- RoHS / REACH

---

## 8. Production Targets

| Parameter | Target |
|--------|-------|
| BOM cost | < 30 EUR |
| Battery life | > 6 months |
| Update interval | adaptive |
| Volume | 1k – 50k units |

---

## 9. Roadmap

Phase 1  
- Wi-Fi prototype ✔

Phase 2  
- GNSS integration

Phase 3  
- LTE Cat-M1

Phase 4  
- Deep sleep optimization

Phase 5  
- Certification

---

## 10. Status

✅ Traccar communication verified  
✅ Movement simulation  
✅ Device management confirmed  

