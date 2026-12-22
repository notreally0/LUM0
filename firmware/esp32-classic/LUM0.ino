/*
  LUM0 - ESP32 Classic firmware
  Bluetooth Classic SPP device name: LUM0

  Target: original ESP32 / ESP32-WROOM development board.
  Relay signal: GPIO23.
  Relay logic: active-HIGH (as tested on this relay module).

  Commands (newline terminated):
    ON
    OFF
    STATUS

  Replies:
    LIGHT:ON
    LIGHT:OFF
*/

#include <Arduino.h>
#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Bluetooth Classic is not enabled. Select an original ESP32 board target."
#endif

BluetoothSerial SerialBT;

constexpr uint8_t RELAY_PIN = 23;
constexpr uint8_t RELAY_ON = HIGH;
constexpr uint8_t RELAY_OFF = LOW;

bool lightState = false;

void setLight(bool on) {
  lightState = on;
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
  SerialBT.println(on ? "LIGHT:ON" : "LIGHT:OFF");
  Serial.println(on ? "LIGHT:ON" : "LIGHT:OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  if (!SerialBT.begin("LUM0")) {
    Serial.println("Bluetooth start failed.");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("LUM0 ready. Pair over Bluetooth Classic.");
}

void loop() {
  if (!SerialBT.available()) {
    delay(10);
    return;
  }

  String command = SerialBT.readStringUntil('\n');
  command.trim();
  command.toUpperCase();

  if (command == "ON") {
    setLight(true);
  } else if (command == "OFF") {
    setLight(false);
  } else if (command == "STATUS") {
    SerialBT.println(lightState ? "LIGHT:ON" : "LIGHT:OFF");
  } else if (command.length() > 0) {
    SerialBT.println("ERROR:UNKNOWN_COMMAND");
  }
}
