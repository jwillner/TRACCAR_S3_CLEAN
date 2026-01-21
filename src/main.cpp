#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"   // WIFI_SSID, WIFI_PASSWORD, DEVICE_ID

// ✅ Positions-Endpoint (osmand) via HTTP auf Port 5055
static const char* TRACCAR_URL = "http://104.248.33.137:5055/";
static const char* DEVICE_ID    = "esp32s3-001";  

// --- simple URL encoder for query values ---
static String urlEncode(const String& s)
{
  const char* hex = "0123456789ABCDEF";
  String out;
  out.reserve(s.length() * 3);

  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = (uint8_t)s[i];
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '-' || c == '_' || c == '.' || c == '~') {
      out += (char)c;
    } else {
      out += '%';
      out += hex[(c >> 4) & 0x0F];
      out += hex[c & 0x0F];
    }
  }
  return out;
}

static void ensureWifi()
{
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("[WIFI] connecting");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < 20000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[WIFI] OK IP=%s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("[WIFI] FAIL");
  }
}

static bool sendTraccar(double lat, double lon)
{
  if (WiFi.status() != WL_CONNECTED) return false;

  // Minimal: id, lat, lon
  String url = String(TRACCAR_URL)
    + "?id=" + urlEncode(DEVICE_ID)
    + "&lat=" + String(lat, 6)
    + "&lon=" + String(lon, 6);

  HTTPClient http;
  http.begin(url);
  int code = http.GET();
  http.end();

  Serial.printf("[TRACCAR] HTTP %d\n", code);
  Serial.println(url);

  return (code > 0 && code < 400);
}

void setup()
{
  Serial.begin(115200);
  delay(500);
  Serial.println("\n[ESP32-S3] Traccar HTTP moving (minimal params)");

  ensureWifi();
}

void loop()
{
  ensureWifi();

  // Startpunkt (Zürich HB-ish, nimm was du willst)
  static const double baseLat = 47.3770;
  static const double baseLon = 8.5410;

  // Ein kleiner "Kreis" aus Punkten (ca. 20..60m Radius, je nach Lat)
  // Schrittweite: 0.00010 ~ 11m in Latitude
  static int step = 0;
  const int steps = 24;

  // einfacher Polygon-Kreis (sin/cos ohne <math.h> geht auch,
  // aber wir nutzen cos/sin direkt)
  double angle = (2.0 * PI * step) / steps;
  double dLat = 0.00010 * cos(angle);
  double dLon = 0.00015 * sin(angle); // Longitude-Skalierung leicht anders

  double lat = baseLat + dLat;
  double lon = baseLon + dLon;

  bool ok = sendTraccar(lat, lon);
  Serial.println(ok ? "[TRACCAR] sent" : "[TRACCAR] failed");

  step = (step + 1) % steps;

  delay(10000); // alle 10s neue Position
}
