/* Laboratory Activity 8 - Sketch 2: I2C scanner
   ESP32-WROOM-32 DevKit V1
   SDA=GPIO21, SCL=GPIO22, 3V3=module VCC, GND=module GND.
   Scans address range 0x01 to 0x7E ONCE at startup.
   If the Serial Monitor missed the scan, press the ESP32 EN/RESET button.
*/
#include <Arduino.h>
#include <Wire.h>

constexpr int I2C_SDA_PIN = 21;
constexpr int I2C_SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  delay(1500);  // Time to open Serial Monitor after reset.

  if (!Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN)) {
    Serial.println("ERROR: I2C bus initialization failed");
    return;
  }
  Wire.setClock(100000);
  Serial.println("Scanning I2C addresses 0x01 to 0x7E...");

  uint8_t devicesFound = 0;
  for (uint8_t address = 0x01; address <= 0x7E; ++address) {
    Wire.beginTransmission(address);
    uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.printf("found device at 0x%02X\n", address);
      ++devicesFound;
    }
  }

  if (devicesFound == 0) {
    Serial.println("No I2C devices found");
  }
  Serial.println("Scan complete. Press EN/RESET to scan again.");
}

void loop() {
  // Lab specifies one scan at startup. Keep empty.
}
