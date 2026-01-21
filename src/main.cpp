#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "secrets.h"

static const char* TRACCAR_HOST = "https://server.traccar.org";
static uint32_t packetCounter = 0;

// --- simple URL encoder for query values ---
static String urlEncode(const String& s)
{
  const char* hex = "0123456789ABCDEF";
  String out;
  out.reserve(s.length() * 3);

  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = (uint8_t)s[i];
    // unreserved characters according to RFC 3986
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

  uint64_t ts = 1700000000000ULL + (uint64_t)millis();

  // Example values
  int batt = 82;            // %
  float vbat = 3.92;        // V
  float temp = 24.6;        // °C
  int sat = 9;
  float hdop = 0.9;
  bool motion = true;

  // IMPORTANT: any free text must be URL-encoded
  String status = "ESP32 online";  // has a space -> must encode

  String url = String(TRACCAR_HOST)
    + "/?id=" + urlEncode(DEVICE_ID)
    + "&lat=" + String(lat, 6)
    + "&lon=" + String(lon, 6)
    + "&timestamp=" + String((unsigned long long)ts)

    // numeric attributes (safe)
    + "&batt=" + String(batt)
    + "&vbat=" + String(vbat, 2)
    + "&temp=" + String(temp, 1)
    + "&sat=" + String(sat)
    + "&hdop=" + String(hdop, 1)
    + "&motion=" + (motion ? "true" : "false")
    + "&counter=" + String(packetCounter++)

    // text attributes (encode!)
    + "&status=" + urlEncode(status);

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  if (!http.begin(client, url)) {
    Serial.println("[TRACCAR] http.begin failed");
    return false;
  }

  int code = http.GET();
  http.end();

  Serial.printf("[TRACCAR] HTTP %d\n", code);
  Serial.println(url);

  return (code > 0 && code < 400);
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n[S3] Traccar attribute sender (url-encoded)");

  ensureWifi();
}

void loop()
{
  static int step = 0;
  double lat = 47.3769 + step * 0.0003;
  double lon = 8.5417 + step * 0.0003;
  step = (step + 1) % 10;

  ensureWifi();

  bool ok = sendTraccar(lat, lon);
  Serial.println(ok ? "[TRACCAR] sent" : "[TRACCAR] failed");

  delay(30000);
}
