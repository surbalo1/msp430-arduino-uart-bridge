# MSP430-Arduino UART Bridge

Serial communication system between MSP430FR6047 and Arduino Nano. The MSP430 uses a state machine to process commands received via UART and sends responses back through the Arduino.

## Hardware Setup

**Required components:**
- MSP430FR6047 LaunchPad
- Arduino Nano
- 3 jumper wires

**Wiring:**
```
MSP430FR6047          Arduino Nano
------------          ------------
P2.0 (TX)      -->    Pin 2 (RX)
P2.1 (RX)      <--    Pin 3 (TX)
GND            ---    GND
```

Make sure both boards share a common ground. The Arduino acts as a bridge between your PC and the MSP430.

## How It Works

The Arduino receives commands from the serial monitor and forwards them to the MSP430. The MSP430 processes these commands using a state machine and sends back responses that the Arduino displays.

**Available commands:**
- `HOLA` - greeting message
- `LED` - led status confirmation
- `TEMP` - temperature reading (returns 25C)

## Installation

**MSP430 side:**
1. Open `msp430/main.c` in Code Composer Studio
2. Build and flash to your MSP430FR6047

**Arduino side:**
1. Open `arduino/bridge.ino` in Arduino IDE
2. Select Arduino Nano and correct COM port
3. Upload the sketch

## Usage

1. Connect both boards as shown in wiring diagram
2. Power up MSP430 first, then Arduino
3. Open Arduino Serial Monitor at 9600 baud
4. Type any command and press enter
5. Response will appear in the monitor

Example:
```
>>> HOLA
Hola desde MSP430!

>>> LED
LED encendido

>>> TEMP
TEMP: 25c
```

## Implementation Details

**MSP430 state machine:**
- `EST_IDLE` - waits for complete command
- `EST_PROCESAR` - validates received command
- `EST_ENVIAR` - sends response via UART
- `EST_LIMPIAR` - clears buffers and resets

**Communication specs:**
- Baud rate: 9600
- Data bits: 8
- Stop bits: 1
- Parity: None
- Flow control: None

**Notes:**
- The MSP430 uses hardware UART (EUSCI_A0)
- Arduino uses SoftwareSerial on pins 2 and 3
- An 8ms delay is added before transmission to sync with SoftwareSerial
- Buffer size is 32 bytes for incoming commands

## Troubleshooting

**Garbled characters:**
- Check baud rates match on both sides
- Verify ground connection
- Make sure only one serial monitor is open

**No response:**
- Verify TX/RX pins are not swapped
- Check that MSP430 is powered and programmed
- Confirm Arduino is on correct COM port

**Commands not recognized:**
- Commands are case sensitive
- Make sure to press enter after typing
- Check for extra spaces

## License

MIT
