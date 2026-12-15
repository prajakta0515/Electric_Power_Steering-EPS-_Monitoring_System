# AS5600 Magnetic Angle Sensor - Working Principle

## 1. Introduction

The AS5600 is a contactless magnetic rotary position sensor. It measures the angular position of a rotating magnet and provides an output corresponding to the measured position.

It uses Hall-effect sensing elements to detect the magnetic field produced by a magnet placed above the sensor.

## 2. Working Principle

1. A diametrically magnetized magnet is placed above the AS5600.
2. As the magnet rotates, the direction of the magnetic field at the sensor changes.
3. The internal Hall sensing elements detect the magnetic field.
4. The internal signal-processing circuit calculates the angular position.
5. The sensor makes the position information available through its output interfaces, including analog output.

## 3. Analog Output

For this experiment, the AS5600 analog OUT pin is connected to the STM32 ADC input.

The sensor converts the measured angular position into an analog voltage. The STM32 ADC measures this voltage and converts it into a digital value.

The actual output voltage range depends on the AS5600 configuration and supply conditions. Therefore, a simple 0-to-360-degree scaling of the STM32 ADC reading is an estimate, not a calibrated angle measurement.

## 4. Application

In the EPS monitoring project, the sensor is being explored as a possible steering-position feedback sensor.

## 5. Experiment Scope

This experiment focuses on reading the analog output using the STM32F407 ADC. It does not yet implement a complete steering-angle calibration or automotive EPS control system.
