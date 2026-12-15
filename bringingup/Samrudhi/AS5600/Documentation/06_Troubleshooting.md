# Troubleshooting - AS5600 and STM32F407

## 1. ADC Reading Is Always Zero

Possible checks:

- Confirm AS5600 OUT is connected to PA0.
- Confirm the sensor and STM32 share GND.
- Confirm ADC1 Channel 0 is selected.
- Confirm PA0 is configured in analog mode.
- Confirm the sensor is powered correctly.
- Check whether the magnet is positioned correctly.

## 2. ADC Reading Does Not Change

Possible checks:

- Rotate the magnet above the sensor.
- Check the magnet orientation and alignment.
- Confirm the sensor analog output is enabled and configured as expected.
- Verify the OUT wire and ground connection.
- Check the ADC input configuration in the CubeIDE project.

## 3. ADC Reading Is Unstable

Possible causes include:

- Loose jumper wires.
- Poor common-ground connection.
- Incorrect magnet placement.
- Electrical noise.
- Supply instability.

Check the wiring and sensor positioning before changing the software.

## 4. Voltage Estimate Does Not Match Expected Value

The current program uses 3.0 V as the assumed reference in its calculation.

The actual ADC reference depends on the MCU analog supply/reference conditions. The displayed formula result is therefore an estimate, not a direct voltage measurement.

## 5. No UART Output

USART2 is initialized at 115200 baud using PA2 and PA3.

However, the current main.c does not call HAL_UART_Transmit(). Therefore, no ADC reading is sent to the serial terminal by this code.

## 6. Angle Does Not Match Physical Rotation

The current angle equation maps the full ADC range to 0-360 degrees. It is not a calibrated conversion.

A proper calibration needs measured ADC values at known angular positions and consideration of the sensor's configured analog output range.

## 7. Safe Testing

Do not connect a voltage above the STM32 ADC input limits. Verify the module's supply and output requirements before connecting or powering the circuit.
