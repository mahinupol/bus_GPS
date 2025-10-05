#include <WiFi.h>
#include <HTTPClient.h>

// WiFi credentials
const char* ssid = "UIU-STUDENT";
const char* password = "12345678";

// Firebase Realtime Database URL
const char* firebaseHost = "https://uiushuttle-tracker-default-rtdb.firebaseio.com/";

// Bus 3 fixed coordinates
const double lat = 23.798060;
const double lng = 90.426007;

void pushLocation() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(firebaseHost) + "bus3.json";
    unsigned long ts = millis(); // timestamp
    String payload = "{\"lat\":" + String(lat, 6) + 
                     ",\"lng\":" + String(lng, 6) + 
                     ",\"lastUpdate\":" + String(ts) + "}";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    int code = http.PUT(payload);
    if(code > 0) Serial.printf("bus3 updated: %d\n", code);
    else Serial.printf("Error updating bus3: %s\n", http.errorToString(code).c_str());
    http.end();
  } else {
    Serial.println("WiFi not connected!");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void loop() {
  pushLocation();
  delay(2000); // update every 2 seconds
}
