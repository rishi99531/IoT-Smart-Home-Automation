# Arduino Smart Home (Wi-Fi + Bluetooth)

Control four light bulbs from a web page (NodeMCU ESP8266) or a phone over Bluetooth (HC-06).

## Features
- 4-channel relay control, plus All ON / All OFF
- Password-protected web panel on your local network
- Bluetooth control that works without a router
- State kept in sync between web and Bluetooth

## Hardware
- Arduino Uno or Nano
- NodeMCU ESP8266
- HC-06 Bluetooth module
- 4-channel 5V relay module (active LOW)
- Resistors: two 1 kΩ, two 2 kΩ
- 5V supply (at least 2 A) and jumper wires

## Wiring
| From | To |
|---|---|
| HC-06 VCC / GND | 5V / GND |
| HC-06 TXD | Uno D10 |
| Uno D11 | HC-06 RXD, through a divider |
| NodeMCU D5 (TX) | Uno pin 0 (RX) |
| Uno pin 1 (TX) | NodeMCU D6 (RX), through a divider |
| Relay IN1–IN4 | Uno D4–D7 |
| Relay VCC / GND | 5V supply / GND |
| NodeMCU VIN / GND | 5V supply / GND |

Connect all grounds together.

**Voltage divider** (5V down to about 3.3V):

    Uno TX pin ── 1 kΩ ──┬── module RX
                         └── 2 kΩ ── GND

## Setup
1. Install the Arduino IDE. In Preferences, add this Boards Manager URL:
   `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. In Boards Manager, install **esp8266**.
3. **Unplug the wires on Uno pins 0 and 1**, upload `arduino_uno`, then reconnect them.
4. Copy `nodemcu_esp8266/secrets.example.h` to `nodemcu_esp8266/secrets.h` and edit it.
5. Select **NodeMCU 1.0 (ESP-12E Module)** and upload `nodemcu_esp8266`.
6. Open Serial Monitor at 115200 baud, note the IP address and open it in a browser.

## Bluetooth control
Pair with HC-06 (PIN usually `1234` or `0000`). In a Bluetooth serial terminal app on Android, set the line ending to newline and send:

| Command | Action |
|---|---|
| `R1 1` / `R1 0` | Relay 1 on / off (same for R2–R4) |
| `ALL 1` / `ALL 0` | All on / off |
| `STATUS` | Reply such as `S:1000` |

HC-06 does not work with iPhones.

## Troubleshooting
- **Upload fails:** disconnect Uno pins 0 and 1.
- **"Arduino not responding":** check D5/D6 wiring and common ground.
- **Relays work in reverse:** swap `ON_LEVEL` and `OFF_LEVEL`.
- **Wi-Fi never connects:** ESP8266 supports 2.4 GHz only.

## Safety
Mains voltage can kill. Test with LEDs or low-voltage loads first, and have a qualified electrician do any mains wiring. Do not expose the web panel to the internet: it uses plain HTTP.

## License
MIT, see [LICENSE](LICENSE).
