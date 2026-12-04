# ESP32-C3 WiFi signal strength (RSSI) logger

A small Arduino sketch that connects to your WiFi and prints the signal strength (RSSI) every 5 seconds, with the WiFi channel, the running minimum, average and maximum, and the current TX power. Use it to compare boards, positions, antenna modifications and TX power settings.

Written for the ESP32-C3 SuperMini, where some boards have a weak antenna design. It works on other ESP32 boards too.

## Use

1. Open `esp32c3_wifi_rssi_test/esp32c3_wifi_rssi_test.ino` in the Arduino IDE (ESP32 board package, board `ESP32C3 Dev Module`, USB CDC On Boot: Enabled).
2. Set `WIFI_SSID` and `WIFI_PASSWORD`. Do not commit your real credentials.
3. Upload and open the Serial Monitor at 115200 baud.

## TX power limit

Set `LIMIT_TX_POWER` to `1` to cap the maximum TX power (default `WIFI_POWER_8_5dBm`). This is the usual workaround for SuperMini boards that disconnect or connect poorly. The limit can only be applied after the WiFi driver has started, so the sketch applies it after `WiFi.mode()`, after `WiFi.begin()` and after the connection is made, and prints whether it worked. The status lines show the TX power in use.

## RSSI rules of thumb (2.4 GHz)

| RSSI | Meaning |
|---|---|
| -50 dBm or better | excellent |
| -50 to -60 dBm | good |
| -60 to -70 dBm | fair |
| -70 to -80 dBm | weak |
| below -80 dBm | very weak, expect drops |

## License

Choose a license (for example MIT) before publishing.
