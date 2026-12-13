# VisionGuard — Obstacle Detection & Emergency SOS Aid

Embedded real-time obstacle detection and emergency SOS system on Arduino Uno (ATmega328P) with HC-SR04 ultrasonic ranging, distance-modulated piezo buzzer feedback, and HC-05 Bluetooth UART telemetry[cite: 11, 17, 19, 25].

## Pinout (ATmega328P)

| Pin | Module | Function |
| :--- | :--- | :--- |
| `D9` | HC-SR04 `TRIG` | `10 µs` ultrasonic trigger pulse |
| `D10` | HC-SR04 `ECHO` | Echo pulse-width measurement |
| `D8` | Piezo Buzzer (`5V`) | Proximity-modulated acoustic alert |
| `D7` | SOS Push Button | Active-LOW distress trigger (`INPUT_PULLUP`) |
| `D0 / D1` | HC-05 Bluetooth (`RX/TX`) | `9600 baud` UART telemetry & SOS dispatch[cite: 25] |

## Validation Results

| Target (cm) | Measured (cm) | Buzzer | SOS Sent | Latency (s) |
| :---: | :---: | :---: | :---: | :---: |
| `100` | `99` | No | No | — |
| `50` | `48` | No | No | — |
| `20` | `19` | Yes | No | `0.25` |
| `10` + SOS | `9` | Yes | Yes | `0.20` |
| Standalone SOS | — | Confirm | Yes | `2.00`[cite: 28] |
