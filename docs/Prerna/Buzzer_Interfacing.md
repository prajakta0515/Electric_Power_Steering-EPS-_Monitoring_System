# Buzzer Interfacing Using STM32F407

## 1. Introduction

A buzzer is an output device used to generate an audible alert. In an embedded system, it can provide warning indications when a particular condition or fault is detected.

In the Automotive Electric Power Steering (EPS) Monitoring and Diagnostics System, the buzzer can be used to alert the user when an abnormal condition is detected.

As an initial hardware bring-up task, a buzzer module was interfaced with the STM32F407 microcontroller using General Purpose Input/Output (GPIO).

## 2. Objective

The objectives of this implementation are:

- Understand GPIO output configuration in STM32F407.
- Interface a buzzer module with the microcontroller.
- Understand the operation of GPIO output pins.
- Control the buzzer using STM32 HAL functions.
- Generate periodic ON and OFF intervals.
- Establish a foundation for implementing fault-based audible alerts in the EPS system.

## 3. Hardware Requirements
- STM32F407 development board
- Active buzzer module

## 4. Buzzer Module Specifications

Parameter                       Specification

Module name                     High Current Active Alarm Buzzer Driver

Operating voltage               3.3 V – 5 V 

Trigger type                    High-level trigger

Interface                       3-pin

Pin Description

Pin                             Function

VCC                             Power supply

GND                             Ground

I/O                             Digital control input

## 5. Buzzer Working Principle

An active buzzer contains an internal oscillator circuit. Therefore, it does not require an externally generated audio frequency for basic operation.

The STM32F407 controls the buzzer through a GPIO output pin.

- When the GPIO output is HIGH, the buzzer is activated.

- When the GPIO output is LOW, the buzzer is deactivated.

The buzzer module used in this implementation is a high-level-trigger module.

## 6. Hardware Connections

The buzzer module is connected to the STM32F407 development board using three jumper wires.

Buzzer Module                   STM32F407 Board

VCC                             3V (3.3 V)

GND                             GND

I/O                             PD8

## 7. GPIO Configuration Using STM32CubeIDE

GPIO stands for General Purpose Input/Output. It allows the microcontroller to communicate with external hardware.

For this implementation, the buzzer control pin is configured as an output.

### Configuration steps

1. Create an STM32 project for the STM32F407 microcontroller.
2. Open the `.ioc` configuration file.
3. Select the GPIO pin connected to the buzzer signal.
4. Configure the pin as GPIO Output.
5. Set the output level and other GPIO settings according to the hardware requirements.
6. Generate the initialization code.
7. Use the generated GPIO definitions in the application.

### GPIO output mode

In output mode, the microcontroller controls the logic level of the selected pin.

- GPIO HIGH: Logic 1.
- GPIO LOW: Logic 0.

## 8. STM32 HAL Functions Used

### 8.1 HAL_GPIO_WritePin()

This HAL function is used to set or reset a GPIO output pin.

General syntax:

`HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);`

Parameters:

- `GPIOx`: GPIO port.
- `GPIO_Pin`: Selected GPIO pin.
- `PinState`: GPIO_PIN_SET or GPIO_PIN_RESET.

**GPIO_PIN_SET:** Sets the selected output pin HIGH.

**GPIO_PIN_RESET:** Sets the selected output pin LOW.

### 8.2 HAL_Delay()

This function provides a blocking delay in milliseconds.

Example:

`HAL_Delay(1000);`

This produces a delay of approximately 1000 milliseconds, or one second.

During this delay, the CPU does not execute the next statement in the same application flow.

## 9. Program Implementation

9.1 Header File

File: buzzer.h

#ifndef BUZZER_H
#define BUZZER_H

#include "main.h"

void Buzzer_Init(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer_Toggle(void);

#endif

9.2 Source File

File: buzzer.c

#include "buzzer.h"

void Buzzer_Init(void)
{
    Buzzer_Off();
}

void Buzzer_On(void)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_Port,
                      BUZZER_Pin,
                      GPIO_PIN_SET);
}

void Buzzer_Off(void)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_Port,
                      BUZZER_Pin,
                      GPIO_PIN_RESET);
}

void Buzzer_Toggle(void)
{
    HAL_GPIO_TogglePin(BUZZER_GPIO_Port,
                       BUZZER_Pin);
}

9.3 Main Application Test
while (1)
  {
	  Buzzer_On();
	  HAL_Delay(1000);

	  Buzzer_Off();
	  HAL_Delay(1000);
  }

## 10. Program Execution Flow

The program follows this sequence:

1. Initialize the HAL library.
2. Initialize the configured GPIO peripheral.
3. Enter the infinite loop.
4. Set the buzzer GPIO pin HIGH.
5. Wait for one second.
6. Set the buzzer GPIO pin LOW.
7. Wait for one second.
8. Repeat the sequence.

## 11. Build and Testing Procedure

### Build procedure

1. Created a new STM32CubeIDE project named EPS_Buzzer_Interfacing.

2. Selected the STM32F407VGT6 microcontroller.

3. Configured PD8 as GPIO Output Push-Pull.

4. Assigned the user label BUZZER.

5. Connected the buzzer module to the STM32F407 board.

6. Implemented the GPIO HIGH and LOW control logic.

7. Built the project successfully.

8. Flashed the program onto the STM32F407 development board.

9. Observed the buzzer operation.

## 12. Test Result

Status: Successfully Tested

The buzzer was successfully interfaced with the STM32F407 development board.

The observed hardware behaviour matched the expected output:

- Buzzer ON for 1 second.
- Buzzer OFF for 1 second.
- Continuous repetition of the ON/OFF sequence.

The STM32CubeIDE project was built successfully with zero errors and zero warnings.

The hardware test confirmed that the STM32F407 GPIO output could control the active buzzer module.

## 13. Application in Automotive EPS Project

In the Automotive Electric Power Steering Monitoring and Diagnostics System, the buzzer will act as an audible warning indicator.

The buzzer can be activated when the system detects conditions such as:

- Motor-related fault.
- Abnormal steering system condition.
- Sensor-related fault.
- Other detected system abnormalities.

In the final application, buzzer control will be integrated with the fault detection and diagnostic logic.

## 14. Conclusion

The active buzzer module was successfully interfaced with the STM32F407 microcontroller using GPIO output control.

## 15. References

1. STM32F407 Reference Manual – RM0090.
2. STM32F407 Datasheet – STMicroelectronics.
3. STM32F4DISCOVERY Board User Manual.
4. High Current Active Alarm Buzzer Driver Module – Product specifications.
5. STM32 HAL GPIO documentation.