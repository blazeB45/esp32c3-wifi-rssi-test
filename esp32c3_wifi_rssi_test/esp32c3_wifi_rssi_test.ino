/*
  ESP32-C3 WiFi signal strength (RSSI) logger
  Board: ESP32-C3 SuperMini (works on other ESP32 boards too)

  Prints the RSSI every 5 seconds, with the WiFi channel, the running minimum,
  average and maximum, and the current TX power. Use it to compare boards,
  positions, antenna modifications and TX power settings.

  Set LIMIT_TX_POWER to 1 to test the usual workaround for SuperMini boards
  with a weak antenna: a lower maximum TX power.

  Do not commit your real WiFi name and password to a public repository.
*/
#include <WiFi.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// 1 = limit the TX power, 0 = leave the default (about 19.5 dBm on the ESP32-C3)
#define LIMIT_TX_POWER 0
const wifi_power_t TX_POWER = WIFI_POWER_8_5dBm;

const uint32_t INTERVAL_MS = 5000;

long     rssiMin = 0;
long     rssiMax = -200;
double   rssiSum = 0;
uint32_t samples = 0;

// Rules of thumb for a 2.4 GHz link
const char* quality(long rssi) {
  if (rssi >= -50) return "excellent";
  if (rssi >= -60) return "good";
  if (rssi >= -70) return "fair";
  if (rssi >= -80) return "weak";
  return "very weak";
}

// The TX power can only be set after the WiFi driver has started, so this is
// called after WiFi.mode(), after WiFi.begin() and after the connection is made.
void applyTxPower() {
#if LIMIT_TX_POWER
  if (WiFi.setTxPower(TX_POWER)) Serial.println("TX power limit applied.");
  else Serial.println("TX power limit NOT applied (WiFi not started yet).");
#endif
}

void printWifiStatus() {
  long rssi = WiFi.RSSI();               // received signal strength in dBm
  if (rssi < rssiMin) rssiMin = rssi;
  if (rssi > rssiMax) rssiMax = rssi;
  rssiSum += rssi;
  samples++;

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.printf("Channel: %d, TX power: %.2f dBm\n", WiFi.channel(), (int)WiFi.getTxPower() * 0.25);
  Serial.printf("Signal Strength (RSSI): %ld dBm (%s)\n", rssi, quality(rssi));
  Serial.printf("Since boot: min %ld, average %.1f, max %ld dBm (%lu samples)\n",
                rssiMin, rssiSum / samples, rssiMax, (unsigned long)samples);
  Serial.println("-----------------------------------");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  applyTxPower();

  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  applyTxPower();

  // Wait until the connection is established
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  applyTxPower();
  Serial.println("");
  Serial.println("Wi-Fi connected successfully!");
  printWifiStatus();
}

void loop() {
  // Check that the connection is still up and print the current signal strength
  if (WiFi.status() == WL_CONNECTED) {
    printWifiStatus();
  } else {
    Serial.println("Connection lost! Reconnecting...");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    applyTxPower();
  }

  delay(INTERVAL_MS);
}
