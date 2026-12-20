# Laboratory Activity 8: Wired Communication — PlatformIO

## Hardware used
- **1× ESP32 DevKit V1 with ESP32-WROOM-32** (of your 2 available DevKit V1 boards)
- USB data cable, jumper wires, optional breadboard
- **1× actual I²C module**: SSD1306 OLED, BME280, or BMP280 (needed only for I²C test)
- Your ESP32-S3 and second ESP32 DevKit V1 are not needed for the assigned single-board tests.

**Important:** These pin assignments are for **ESP32 DevKit V1 / WROOM-32**. Do not change the PlatformIO `board` option to an ESP32-S3 without reviewing the GPIO pinout and changing the code.

## Required wiring / completed pin table

| Signal | GPIO used | Connection |
|---|---:|---|
| UART TX | 17 | Jumper GPIO17 to GPIO16 |
| UART RX | 16 | Jumper GPIO16 to GPIO17 |
| I²C SDA | 21 | I²C module SDA |
| I²C SCL | 22 | I²C module SCL |
| SPI SCK | 18 | Set in code; no external SCK wire needed for loopback |
| SPI MOSI | 23 | Jumper GPIO23 to GPIO19 |
| SPI MISO | 19 | Jumper GPIO19 to GPIO23 |
| SPI CS | 27 | Set in code; no external CS wire needed for loopback |

![Wiring diagram]

- **UART:** one wire, GPIO17 (TX) ↔ GPIO16 (RX)
- **I²C:** module SDA → GPIO21, SCL → GPIO22, VCC → ESP32 **3V3**, GND → ESP32 GND
- **SPI:** one wire, GPIO23 (MOSI) ↔ GPIO19 (MISO); GPIO18 SCK and GPIO27 CS are configured in code.

**Safety:** Disconnect USB *before* rewiring. Do not connect any GPIO to 5 V. Use an I²C module that works with 3.3 V supply and 3.3 V logic. Check the actual GPIO labels printed on your DevKit because physical header layouts differ.

## PlatformIO project folders

```text
Laboratory_8_Wired_Communication_PlatformIO/
├── uart_loopback/
│   ├── platformio.ini
│   └── src/main.cpp
├── i2c_scanner/
│   ├── platformio.ini
│   └── src/main.cpp
├── spi_loopback/
│   ├── platformio.ini
│   └── src/main.cpp
├── evidence/README.md
├── wiring_diagram.png
├── wiring_diagram.svg
├── .gitignore
└── README.md
```

**Every sketch is a separate, standalone PlatformIO project.** In VS Code, select **File → Open Folder** and open the desired sketch folder (e.g., `uart_loopback`), not the whole ZIP. Click PlatformIO **Build**, then **Upload**, then **Monitor**. The specified `board = esp32dev` works with ESP32-WROOM-32 DevKit V1.

For each folder you can also run in the VS Code terminal:

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

If more than one COM port is present, find your ESP32's port with `pio device list`, then use `pio run -t upload --upload-port COM3` and `pio device monitor -p COM3 -b 115200` (replace COM3 with your actual port).

## Exact laboratory procedure (in assignment order)

1. **Fill pin table first.** The table above can be copied to your report.
2. **Sketch 1 — UART with jumper:** Unplug USB, connect GPIO17 ↔ GPIO16, reconnect, open `uart_loopback`, upload, monitor at **115200** and capture the returned `PING` message approximately once a second. `Serial2` communicates at **9600, 8-N-1**; USB Serial Monitor defaults to **115200**. Do not confuse these speeds.
3. **UART without jumper:** Disconnect USB, remove the GPIO17↔GPIO16 wire, reconnect, monitor and capture the changed result. If the output seems unchanged, reset the ESP32; without the jumper, there should be no regular echo.
4. **Sketch 2 — I²C with module:** Disconnect USB; wire SDA=GPIO21, SCL=GPIO22, VCC=3V3 and GND=GND. Open `i2c_scanner`, upload, open monitor at **115200**. It scans **0x01 to 0x7E once at startup**. If you miss the output, press the board's EN/RESET button. Record your real module address (for example OLED often 0x3C/0x3D; BMP280/BME280 often 0x76/0x77 but verify from output).
5. **I²C without module:** Disconnect USB, remove the four I²C wires, reconnect and press EN/RESET. Record `No I2C devices found` or the actual serial output.
6. **Sketch 3 — SPI with jumper:** Disconnect USB, connect GPIO23 ↔ GPIO19 and no other external SPI wires. Open `spi_loopback`, upload and monitor at **115200**. SPI uses **1 MHz, MSB-first, SPI mode 0**. Once a second the sketch pulls CS LOW, transfers **0xA5**, then pulls CS HIGH and prints sent/received bytes. Save your observed result.
7. **SPI without jumper:** Disconnect USB, remove the wire, reconnect and record received values. An undriven MISO pin can give unpredictable results.
8. **Baud-rate experiment:** Reconnect the UART jumper with USB disconnected, then reopen `uart_loopback/src/main.cpp`. Change **only** `USB_MONITOR_BAUD` from **115200** to **9600**, re-upload, and observe the output in the monitor **first at 115200**, then at **9600**. For PlatformIO CLI, stop the existing monitor (Ctrl+C) and use `pio device monitor -b 115200` or `pio device monitor -b 9600`. Record both outputs. Restore `USB_MONITOR_BAUD = 115200` and re-upload when done.

**Note:** `monitor_speed = 115200` in `platformio.ini` is the PlatformIO **monitor's** setting, not the ESP32 sketch's USB baud. For the step-8 monitor test, override it with `pio device monitor -b 9600`, or temporarily change `monitor_speed` and reopen Monitor. The code's `LOOPBACK_BAUD` remains 9600 for all UART tests.

## Expected versus observed results

**Fill Expected before running. Enter real results only in Observed.**

| Test | Expected | Observed (replace after running) |
|---|---|---|
| UART with jumper | `PING` appears roughly once per second | TODO |
| UART without jumper | `PING` echo stops | TODO |
| I²C with module | Found I²C address (`0x..`) | TODO: real address |
| I²C without module | `No I2C devices found` | TODO |
| SPI with jumper | `sent 0xA5, received 0xA5` | TODO |
| SPI without jumper | Different, floating, or unstable received value | TODO |
| Sketch 9600, monitor 115200 | Garbled / unreadable serial text | TODO |
| Sketch 9600, monitor 9600 | Readable periodic `PING` | TODO |

## Required README question answers

1. **Why does UART need both sides to use the same baud rate, while SPI uses a clock line?** UART is asynchronous; the sender and receiver must agree on symbol timing (baud rate) to decode the bits. SPI is synchronous; its clock (SCK) controls when bits are sampled, so separate baud matching is unnecessary.
2. **Why can two devices with the same address not share one I²C bus?** Both devices may acknowledge and respond to the same address, causing conflicting or ambiguous communication. Change one address if supported or use an I²C multiplexer to isolate devices.
3. **Why is CS set HIGH between SPI transfers?** An active-low chip-select marks the selected SPI device; setting CS HIGH deselects it so it does not treat unrelated transfers as its own. This lab's loopback wire has no actual slave device, but the sketch still demonstrates correct CS toggling.

## Serial Monitor evidence to collect

Put a **real** screenshot or recorded text output in `evidence/` for every test: UART with/without jumper; I²C with/without module; SPI with/without jumper; and the two baud-rate monitor settings. Add the wiring diagram or a labeled photo, completed results table, and question answers to your GitHub submission.

**Do not submit fabricated observations.** Without the physical I²C module, the required *with-module* result is not complete.

## GitHub commit process

In the **root** `Laboratory_8_Wired_Communication_PlatformIO` folder, open the terminal:

```powershell
git init
git add .gitignore README.md wiring_diagram.png wiring_diagram.svg
git commit -m "docs: add Lab 8 wiring and instructions"
git add uart_loopback
git commit -m "feat: add UART loopback PlatformIO project"
git add i2c_scanner
git commit -m "feat: add I2C scanner PlatformIO project"
git add spi_loopback
git commit -m "feat: add SPI loopback PlatformIO project"
```

After you have physically tested and saved real evidence:

```powershell
git add README.md evidence
git commit -m "docs: record actual Lab 8 test observations"
git branch -M main
git remote add origin 
git push -u origin main
```
