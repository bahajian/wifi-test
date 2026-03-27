#include <Arduino.h>
#include <WiFi.h>

// --- Configuration ---
const char* ssid = "PSA";
const char* password = "ParsSystem"; // NULL means no password (Open Network)

void setup() {
  Serial.begin(115200);
  delay(2000); // Give serial monitor time to open
  
  Serial.println("\n--- WiFi Reset & Test Sequence ---");

  // 1. Completely wipe existing WiFi settings from flash memory
  Serial.println("Wiping saved credentials...");
  WiFi.disconnect(true, true); 
  delay(1000);

  // 2. Set mode to Station
  WiFi.mode(WIFI_STA);
  delay(100);

  // 3. Start connection attempt
  Serial.printf("Attempting to connect to Open SSID: %s\n", ssid);
  
  // Note: For an open network, we pass the SSID and NULL for the password
  WiFi.begin(ssid, password);

  // 4. Connection Loop (Timeout after 20 seconds)
  int counter = 0;
  while (WiFi.status() != WL_CONNECTED && counter < 40) {
    delay(500);
    Serial.print(".");
    counter++;
  }

  // 5. Final Report
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ SUCCESS!");
    Serial.print("Connected to: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal Strength (RSSI): ");
    Serial.println(WiFi.RSSI());
  } else {
    Serial.println("\n❌ FAILED.");
    Serial.println("Check if 'dlink' is within range and is actually an OPEN network.");
    
    // Scan for nearby networks to see if 'dlink' is visible
    Serial.println("Scanning for available networks...");
    int n = WiFi.scanNetworks();
    for (int i = 0; i < n; ++i) {
      Serial.printf("%d: %s (%d)%s\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i), 
                    (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " [OPEN]" : " [LOCKED]");
    }
  }
}

void loop() {
  // Nothing to do here for a connection test
}