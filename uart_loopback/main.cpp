/* Laboratory Activity 8 - Sketch 1: UART loopback
   ESP32-WROOM-32 DevKit V1
   Connect GPIO17 (TX2) directly to GPIO16 (RX2) with ONE jumper.
   Keep USB Serial Monitor at 115200 except during the baud-rate test.
*/
#include <Arduino.h>

constexpr int UART_TX_PIN = 17;
constexpr int UART_RX_PIN = 16;

// For the final lab experiment, temporarily change ONLY this to 9600.
// Re-upload, leave monitor at 115200, then try monitor at 9600.
// Restore 115200 and re-upload after recording observations.
constexpr uint32_t USB_MONITOR_BAUD = 115200;
constexpr uint32_t LOOPBACK_BAUD   = 9600;

unsigned long previousSendMs = 0;

void setup() {
  Serial.begin(USB_MONITOR_BAUD);
  Serial2.begin(LOOPBACK_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
  delay(600);
  Serial.println("UART loopback started; TX=GPIO17, RX=GPIO16");
  Serial.println("Listening for echoed bytes...");
}

void loop() {
  // UART2 sends one PING message every second.
  if (millis() - previousSendMs >= 1000) {
    previousSendMs = millis();
    Serial2.print("PING\n");
  }

  // Only bytes physically received on GPIO16 are printed.
  // Removing the jumper stops the regular PING echoes.
  while (Serial2.available()) {
    Serial.write(Serial2.read());
  }
}
