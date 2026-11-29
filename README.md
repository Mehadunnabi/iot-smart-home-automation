# IoT Smart Home Automation & Safety System

A NodeMCU (ESP8266 V3) smart home prototype built inside a two-compartment scale model. It handles automatic room lighting, pushbutton servo door access, temperature/humidity logging, and automatic gas-leak ventilation.

![Scale model setup](media/house-model.jpeg)

## What it does

- **Day/night lighting:** An LDR + 10k-ohm voltage divider on `D1` switches the interior white LED (`D6`) on when it gets dark.
- **Motorized entrance door:** Pressing the front tactile button (`D2`) toggles an SG90 micro servo (`D5`) between `0` deg (closed) and `90` deg (open).
- **Gas leak detection & exhaust:** An MQ-2 sensor on `A0` monitors for LPG/butane/smoke. Once the analog reading hits `450`, the NodeMCU pulses the red warning LED (`D7`) and 5V buzzer (`D8`) and turns on a 5V DC exhaust fan through a 2N2222 NPN transistor (`D3`).
- **Climate monitoring:** A DHT11 on `D4` logs temperature and humidity over serial every 2 seconds and also turns on the exhaust fan if room temperature reaches `32.0 C`.

## Repository structure

```text
├── firmware/
│   └── smart_home_nodemcu/
│       └── smart_home_nodemcu.ino
├── hardware/
│   └── circuit-schematic.jpg
└── media/
    ├── breadboard-setup.jpg
    ├── internal-assembly.jpg
    ├── house-model.jpeg
    └── demo.mp4
```

## Hardware & pinout

| Pin | GPIO | Connected Component | Notes |
| --- | --- | --- | --- |
| `A0` | ADC0 | MQ-2 Gas Sensor | Analog output (0-1023), threshold set to `450` |
| `D1` | GPIO5 | LDR + 10k-ohm divider | Digital threshold input |
| `D2` | GPIO4 | Door pushbutton | `INPUT_PULLUP`, active LOW |
| `D3` | GPIO0 | 2N2222 NPN BJT base (via 1k-ohm) | Low-side switch for 5V DC exhaust fan |
| `D4` | GPIO2 | DHT11 sensor | 1-wire temp & humidity |
| `D5` | GPIO14 | SG90 micro servo | 50Hz PWM (0 deg / 90 deg) |
| `D6` | GPIO12 | White room LED | Automated interior light |
| `D7` | GPIO13 | Red alarm LED | Pulses during gas alert |
| `D8` | GPIO15 | 5V active piezo buzzer | Pulses during gas alert |

## Setup & flashing

1. Install the **ESP8266** board package in Arduino IDE (`NodeMCU 1.0 (ESP-12E Module)`).
2. Install the **DHT sensor library** by Adafruit (plus Adafruit Unified Sensor). `ESP8266WiFi` and `Servo` come bundled with the ESP8266 core.
3. Open `firmware/smart_home_nodemcu/smart_home_nodemcu.ino` and upload.
4. Open Serial Monitor at `115200` baud to view telemetry and gas alerts.

## Notes & limitations

- **MQ-2 warm-up:** The MQ-2 heater needs 1-2 minutes to stabilize after power-up; readings right after boot will be higher than normal. Adjust `GAS_THRESHOLD` in the sketch based on your ambient baseline.
- **Boot pins on ESP8266:** `D3` (GPIO0), `D4` (GPIO2), and `D8` (GPIO15) affect ESP8266 boot mode. Keep the buzzer/fan load light or disconnect `D8` if flashing fails.
- **Fan driver:** Adding a flyback diode (1N4007) across the 5V DC fan terminals is recommended to protect the 2N2222 transistor from inductive spikes.

## Circuit & build photos

- Schematic: [hardware/circuit-schematic.jpg](hardware/circuit-schematic.jpg)
- Breadboard prototype: [media/breadboard-setup.jpg](media/breadboard-setup.jpg)
- Internal wiring: [media/internal-assembly.jpg](media/internal-assembly.jpg)
- Demo clip: [media/demo.mp4](media/demo.mp4)

![Circuit schematic](hardware/circuit-schematic.jpg)
