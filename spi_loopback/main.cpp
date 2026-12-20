/* Laboratory Activity 8 - Sketch 3: SPI loopback
   ESP32-WROOM-32 DevKit V1
   Connect GPIO23 (MOSI) directly to GPIO19 (MISO) with ONE jumper.
   GPIO18 (SCK) and GPIO27 (CS) are configured in code; no external
   connections are required for this direct loopback demonstration.
*/
#include <Arduino.h>
#include <SPI.h>

constexpr int SPI_SCK_PIN  = 18;
constexpr int SPI_MISO_PIN = 19;
constexpr int SPI_MOSI_PIN = 23;
constexpr int SPI_CS_PIN   = 27;
constexpr uint8_t TEST_BYTE = 0xA5;

void setup() {
  Serial.begin(115200);
  SPI.begin(SPI_SCK_PIN, SPI_MISO_PIN, SPI_MOSI_PIN, SPI_CS_PIN);
  pinMode(SPI_CS_PIN, OUTPUT);
  digitalWrite(SPI_CS_PIN, HIGH);
  delay(600);
  Serial.println("SPI loopback started at 1 MHz, MSB first, MODE0");
}

void loop() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(SPI_CS_PIN, LOW);
  uint8_t received = SPI.transfer(TEST_BYTE);
  digitalWrite(SPI_CS_PIN, HIGH);
  SPI.endTransaction();

  Serial.printf("sent 0x%02X, received 0x%02X\n", TEST_BYTE, received);
  delay(1000);
}
