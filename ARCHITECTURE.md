# ARCHITECTURE.md

## System Architecture – ESP32-S3 Traccar HTTP Tracker

### Overview
This project implements a lightweight GPS tracker compatible with **Traccar** using pure **HTTP GET** requests.

The design goal is:
- minimal firmware complexity
- very low power consumption
- full compatibility with Traccar Server
- easy migration to LTE Cat-M1 / NB-IoT

---

## High-Level Architecture

```
+------------------+
|  ESP32-S3 MCU    |
|------------------|
| - Wi-Fi Client   |
| - HTTP Client    |
| - Movement Sim   |
| - GNSS (future)  |
+--------+---------+
         |
         | HTTP GET
         v
+--------------------------+
|  Traccar Server          |
|--------------------------|
|  Port 8082 (HTTP)        |
|  Device Manager          |
|  Position Storage        |
|  Web UI / API             |
+--------------------------+
```

---

## Communication Flow

1. ESP32 boots
2. Wi-Fi connects
3. Device-ID is loaded
4. Position is generated or read from GNSS
5. HTTP GET request is sent
6. Traccar validates device id
7. Position stored
8. Web UI updates in real time

---

## Transport Layer

| Layer | Technology |
|------|------------|
| L7 | HTTP 1.1 |
| L4 | TCP |
| L3 | IPv4 |
| L2 | Wi-Fi |
| Security | none (HTTP, not HTTPS) |

---

## Device Identity

Traccar uses **string-based unique identifiers**.

Examples:
- esp32s3-001
- tracker-demo-01
- imei356938035643809

No numeric restriction applies.

---

## Supported Hardware

- ESP32-S3 DevKitC
- ESP32-C6
- ESP32-S3 custom PCB

Future:
- SIM7080G
- nRF9161
- u-blox M10 GNSS

---

## Future Architecture Extension

```
ESP32
 ├─ GNSS UART
 ├─ Accelerometer (Wake-on-Motion)
 ├─ LTE Cat-M1 modem
 ├─ Li-Ion battery
 └─ Deep Sleep controller
```

---

## Summary

✔ extremely simple  
✔ scalable  
✔ proven Traccar compatibility  
✔ ready for production tracker design  

