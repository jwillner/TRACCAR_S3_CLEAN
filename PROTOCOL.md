# PROTOCOL.md

## Traccar HTTP Protocol Reference

### Endpoint

```
http://<server-ip>:8082/
```

Example:

```
http://104.248.33.137:8082/
```

---

## Required Parameters

| Parameter | Description |
|----------|-------------|
| id | unique device identifier |
| lat | latitude (decimal) |
| lon | longitude (decimal) |

Minimal valid request:

```
GET /?id=esp32s3-001&lat=47.3770&lon=8.5410
```

---

## Optional Parameters

| Parameter | Unit | Example |
|----------|------|---------|
| speed | knots | 8.1 |
| bearing | degrees | 123 |
| altitude | meters | 410 |
| battery | volts | 3.95 |
| batteryLevel | percent | 87 |
| motion | boolean | true |
| timestamp | unix seconds | 1700000000 |

---

## Example Full Request

```
http://104.248.33.137:8082/?
id=esp32s3-001
&lat=47.3770
&lon=8.5410
&speed=8.1
&bearing=135
&battery=3.95
&motion=true
```

---

## Timestamp Handling

### Important

If timestamp is omitted:
- Traccar automatically inserts server time

If timestamp is present:
- must be **Unix seconds**
- NOT milliseconds

Correct:
```
timestamp=1700000000
```

Wrong:
```
timestamp=1700000000000
```

---

## HTTP Responses

| Code | Meaning |
|------|--------|
| 200 | OK – accepted |
| 400 | malformed request |
| 401 | unknown device |
| 404 | wrong endpoint |

---

## Common Mistakes

❌ using port 5055 (OSMAND TCP)  
❌ sending milliseconds timestamp  
❌ missing device id  
❌ HTTPS without certificate  
❌ wrong parameter names  

---

## Verified Working Test

```
curl "http://SERVER:8082/?id=test123&lat=47.37&lon=8.54"
```

---

## Summary

✔ Stateless HTTP  
✔ extremely tolerant parser  
✔ ideal for low-power IoT  
✔ compatible with Cat-M1 / NB-IoT  

