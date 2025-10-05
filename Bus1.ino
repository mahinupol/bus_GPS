#include <TinyGPSPlus.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <HardwareSerial.h>

// ---------------- GPS pins ----------------
static const int RXPin = 16, TXPin = 17;
static const uint32_t GPSBaud = 9600;

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // UART2 for GPS

// ---------------- WiFi credentials ----------------
const char* ssid = "UIU-STUDENT";
const char* password = "12345678";

// ---------------- Firebase Realtime Database ----------------
const char* firebaseHost = "https://uiushuttle-tracker-default-rtdb.firebaseio.com/";

// ---------------- Track previous GPS ----------------
double lastLat = 0.0, lastLng = 0.0;
unsigned long lastPushTime = 0;

// ---------------- Push GPS to Firebase ----------------
void pushLocation(String bus, double lat, double lng) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected!");
    return;
  }

  HTTPClient http;
  String url = String(firebaseHost) + bus + ".json";
  unsigned long ts = millis();

  String payload = "{\"lat\":" + String(lat, 6) +
                   ",\"lng\":" + String(lng, 6) +
                   ",\"lastUpdate\":" + String(ts) + "}";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  int code = http.PUT(payload);

  if (code > 0)
    Serial.printf("%s updated (HTTP %d)\n", bus.c_str(), code);
  else
    Serial.printf("Error updating %s: %s\n", bus.c_str(), http.errorToString(code).c_str());

  http.end();
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);
  gpsSerial.begin(GPSBaud, SERIAL_8N1, RXPin, TXPin);

  Serial.print("Connecting to WiFi ");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

// ---------------- Loop ----------------
void loop() {
  while (gpsSerial.available() > 0) {
    if (gps.encode(gpsSerial.read())) {
      if (gps.location.isValid()) {
        double lat = gps.location.lat();
        double lng = gps.location.lng();

        // Push instantly when position changes significantly or after 3s
        double distanceMoved = abs(lat - lastLat) + abs(lng - lastLng);
        if (distanceMoved > 0.00005 || millis() - lastPushTime > 3000) {
          pushLocation("bus1", lat, lng);

          // Demo: simulated other buses (optional)
          pushLocation("bus2", lat + 0.001, lng + 0.001);
          pushLocation("bus3", lat - 0.001, lng - 0.001);
          pushLocation("bus4", lat + 0.002, lng - 0.002);

          lastLat = lat;
          lastLng = lng;
          lastPushTime = millis();
        }
      }
    }
  }
}
