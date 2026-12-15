# AS5600 to STM32F407 - Hardware Connections

## 1. Hardware Used

- STM32F407VGT607 development board
- AS5600 magnetic rotary position sensor module
- USB connection for powering/programming the STM32 board
- Jumper wires

## 2. Connections

| AS5600 module pin | STM32F407 connection |
|---|---|
| VCC | 3.3 V supply |
| GND | GND |
| OUT | PA0 |

The OUT signal is connected to PA0, which is configured as ADC1_IN0.

## 3. STM32 ADC Pin

The STM32 project configures ADC1 Channel 0. In the STM32F407, ADC1_IN0 is available on PA0.

The GPIO is configured in analog mode with no internal pull-up or pull-down.

## 4. UART Pin Configuration

The project also initializes USART2:

| STM32 pin | USART2 function |
|---|---|
| PA2 | USART2_TX |
| PA3 | USART2_RX |

USART2 is configured for 115200 baud, 8 data bits, no parity and 1 stop bit.

Important: The current main.c initializes USART2 but does not transmit ADC readings. These pins are documented as configured UART pins, not as a confirmed working serial-output demonstration.

## 5. Connection Notes

- Ensure the sensor and STM32 share a common ground.
- Check the sensor module's supply requirements before powering it.
- Do not apply a voltage to PA0 that exceeds the STM32 ADC input limits.
- Keep the magnet correctly positioned above the sensor.
- The exact physical wiring should be checked against the module pin labels before powering the circuit.
