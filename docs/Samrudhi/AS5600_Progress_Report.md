# AS5600 Sensor Interface - Progress Report

## Project

Automotive Electronic Power Steering (EPS) Monitoring System

## Team Member

Samrudhi - AS5600 sensor interfacing

## Objective

To interface an AS5600 magnetic rotary position sensor with the STM32F407VGT607 and investigate reading its analog output using the STM32 ADC.

## Hardware

* STM32F407VGT607 development board
* AS5600 magnetic rotary position sensor module
* Jumper wires
* USB connection for the development board

## Software and Tools

* STM32CubeIDE
* STM32 HAL
* STM32CubeMX configuration through the .ioc project file
* C programming language

## Work Completed

1. Created an STM32CubeIDE project for the STM32F407 target.
2. Configured ADC1 for 12-bit conversion.
3. Selected ADC1 Channel 0 on PA0.
4. Configured PA0 in analog mode.
5. Implemented ADC start, polling, reading and stop operations using HAL.
6. Added voltage-estimation and scaled-angle calculations.
7. Initialized USART2 at 115200 baud.
8. Prepared the STM32CubeIDE project for addition to the team's GitHub repository.

## 

## Current Limitations

* The voltage calculation uses an assumed 3.0 V reference.
* The angle calculation is not calibrated against known physical angles.
* UART transmission is not implemented in this version.
* EPS fault detection, CAN communication and motor control are outside the scope of this sensor experiment.

## Next Steps

1. Perform and record stationary, clockwise and anticlockwise tests.
2. Record ADC values at known magnet positions.
3. Investigate sensor output range and calibration.
4. Review the experiment results with the project team.
5. Integrate the verified sensor data into the larger EPS project when ready.

## Conclusion

The current work establishes a basic AS5600 analog-output acquisition experiment using STM32F407 ADC1. Calibration and further validation are required before using the calculated angle as a reliable steering-position measurement.

