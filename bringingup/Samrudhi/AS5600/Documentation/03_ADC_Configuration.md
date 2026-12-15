# STM32F407 ADC Configuration

## 1. ADC Overview

An Analog-to-Digital Converter (ADC) converts an analog voltage into a digital number that a microcontroller can process.

The AS5600 analog OUT signal is connected to PA0. The STM32 reads this signal using ADC1 Channel 0.

## 2. Configuration Used

| Parameter | Project setting |
|---|---|
| ADC peripheral | ADC1 |
| ADC channel | ADC_CHANNEL_0 |
| Input pin | PA0 / ADC1_IN0 |
| Resolution | 12-bit |
| Digital range | 0 to 4095 |
| Data alignment | Right |
| Conversion mode | Single conversion |
| Trigger | Software start |
| Sampling time | 84 ADC cycles |
| Number of conversions | 1 |

## 3. ADC Conversion

For a 12-bit ADC:

2^12 = 4096 possible digital levels.

The digital result ranges from 0 to 4095.

The approximate voltage calculation is:

Voltage = (ADC reading x reference voltage) / 4095

The current project uses:

voltage = (adc_value * 3.0f) / 4095.0f;

This calculation assumes a 3.0 V reference value. It does not measure or verify the actual ADC reference voltage.

## 4. Conversion Sequence

1. HAL_ADC_Start() starts an ADC conversion.
2. HAL_ADC_PollForConversion() waits for conversion completion.
3. HAL_ADC_GetValue() retrieves the digital result.
4. The program calculates estimated voltage and scaled angle.
5. HAL_ADC_Stop() stops the ADC.
6. HAL_Delay(200) introduces a 200 ms delay before the next reading.

## 5. Angle Scaling Used in the Experiment

The program calculates:

steering_angle = (adc_value * 360.0f) / 4095.0f;

This maps the complete 12-bit ADC range to 0-360 degrees mathematically.

It is only a scaled estimate. It does not account for the actual analog-output voltage range, sensor configuration, magnet alignment, offset, or calibration.

A calibrated angle requires experimental calibration and verification against known physical positions.
