# Experimental Results - AS5600 ADC Reading

## 1\. Objective

To interface the AS5600 analog output with the STM32F407 and observe the ADC digital reading.

## 2\. Experimental Setup

* Sensor: AS5600 magnetic rotary position sensor
* Microcontroller: STM32F407VGT607
* ADC: ADC1 Channel 0
* ADC input: PA0
* ADC resolution: 12-bit
* Sampling time: 84 ADC cycles

## 3\. Previously Observed Readings

During earlier sensor experiments, ADC readings around 2842-2843 were observed under a particular sensor/magnet position.

An earlier experimental note also recorded a voltage estimate of approximately 2.14 V. However, this value does not match the mathematical result obtained from an ADC reading of 2842 using a 3.3 V multiplier. Therefore, the earlier voltage estimate is retained only as an unverified historical observation and is not used for the calculations below.

The current main.c uses a 3.0 V multiplier. For an ADC reading of 2842, this formula calculates approximately 2.08 V.

These observations are not a complete calibration dataset.



### 4\. Current Code Calculations

The current code calculates:

* ADC reading: 0 to 4095
* Voltage estimate: ADC reading multiplied by 3.0 / 4095
* Scaled angle: ADC reading multiplied by 360 / 4095

For an ADC reading of 2842, the current code's mathematical outputs are approximately:

* Voltage estimate: 2.08 V
* Scaled angle: 249.8 degrees

These are calculated values, not independently verified physical voltage or steering-angle measurements.

## 5\. Results Status

The code contains the ADC acquisition and calculation logic. USART2 is initialized, but the current main.c does not transmit the results to a serial terminal.

Record further measurements here after testing:

|Magnet condition|ADC reading|Calculated voltage|Calculated angle|
|-|-:|-:|-:|
|Stationary|To be recorded|To be calculated|To be calculated|
|Clockwise rotation|To be recorded|To be calculated|To be calculated|
|Anticlockwise rotation|To be recorded|To be calculated|To be calculated|

## 6\. Conclusion

The experiment establishes the ADC acquisition path from the AS5600 analog output to STM32F407 ADC1. Further testing and calibration are required before treating the calculated value as an accurate steering angle.

