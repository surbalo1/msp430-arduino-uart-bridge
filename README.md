<div align="center">

# 🔗 MSP430-Arduino UART Bridge

[![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=black)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://arduino.cc)
[![TI](https://img.shields.io/badge/TI_MSP430-CC0000?style=for-the-badge&logo=ti&logoColor=white)](https://www.ti.com/microcontrollers-mcus-processors/msp430-microcontrollers/overview.html)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)

**Serial communication bridge between MSP430 and Arduino with command state machine.**

*UART bridge • State machine • PC-to-MCU gateway*

</div>

---

## 📋 Overview

A serial communication system where Arduino acts as a bridge between your PC and an MSP430FR6047. The MSP430 processes commands using a state machine and sends responses back through Arduino.

---

## 🏗️ System Architecture

```
┌────────────┐      ┌─────────────┐      ┌──────────────┐
│     PC     │ USB  │   Arduino   │ UART │  MSP430FR6047 │
│  (Serial   │◄────►│    Nano     │◄────►│  (State      │
│  Monitor)  │      │  (Bridge)   │      │   Machine)   │
└────────────┘      └─────────────┘      └──────────────┘
```

---

## 🔌 Wiring

| MSP430FR6047 | Signal | Arduino Nano |
|:------------:|:------:|:------------:|
| **P2.0** | TX → | **Pin 2** (RX) |
| **P2.1** | RX ← | **Pin 3** (TX) |
| **GND** | — | **GND** |

---

## 📡 Commands

| Command | Response |
|:-------:|----------|
| `HOLA` | Greeting message |
| `LED` | LED status confirmation |
| `TEMP` | Temperature reading (25°C) |

### Example Session

```
>>> HOLA
Hola desde MSP430!

>>> LED
LED encendido

>>> TEMP
TEMP: 25c
```

---

## ⚙️ State Machine

| State | Function |
|-------|----------|
| `EST_IDLE` | Wait for complete command |
| `EST_PROCESAR` | Validate received command |
| `EST_ENVIAR` | Send response via UART |
| `EST_LIMPIAR` | Clear buffers and reset |

---

## 🚀 Quick Start

**MSP430:**
```bash
# Open msp430/main.c in Code Composer Studio
# Build and flash to MSP430FR6047
```

**Arduino:**
```bash
# Open arduino/bridge.ino in Arduino IDE
# Upload to Arduino Nano
# Open Serial Monitor @ 9600 baud
```

---

## 📄 License

MIT License

---

<div align="center">

[![GitHub](https://img.shields.io/badge/Star_on_GitHub-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/surbalo1/msp430-arduino-uart-bridge)

</div>
