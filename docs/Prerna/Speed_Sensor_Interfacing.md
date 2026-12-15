# Speed Sensor Interfacing Using STM32F407

## 1. Introduction

A speed sensor is used to detect the rotational movement of a motor.

In this project, an optical groove coupler speed sensor is used to detect the slots of a rotating disc. When the disc rotates, its slots repeatedly interrupt the optical path of the sensor.

The sensor generates digital output pulses, which are received by the STM32F407 microcontroller.

The STM32 counts these pulses using an external interrupt and calculates the pulse rate in pulses per second (PPS).

The pulse count can later be used to calculate motor speed in RPM (Revolutions Per Minute) when the slotted disc is available.

## 2. Objective

- Interface an optical speed sensor with STM32F407.
- Understand the working principle of an optical sensor.
- Configure GPIO as an external interrupt input.
- Detect rising edges using EXTI.
- Count pulses using an interrupt callback.
- Calculate pulses per second using a time interval of one second.
- Understand how pulse counting can be used for RPM calculation.

## 3. Hardware Requirements

1. STM32F407G-DISC1 development board.
2. Groove Coupler Speed Measuring Sensor Module.
3. Breadboard (optional).
4. Jumper wires.
5. USB cable for programming and debugging.
6. Slotted encoder disc (required for actual motor RPM testing).

## 4. Sensor Specifications

The sensor module has four pins:
 Pin                        Function  VCC                        Power supply 3.3V–5V
 GND                        Ground 
 DO                         Digital output 
 AO                         Analog output 

**DO (Digital Output):** Provides a digital switching signal when the optical condition changes.

**AO (Analog Output):** Provides an analog signal and is not used in the current implementation.

## 5. Working Principle

The optical speed sensor consists of an infrared light transmitter and receiver positioned on opposite sides of a U-shaped gap.

### When the optical path is clear

1. Infrared light reaches the receiver.
2. The receiver detects the light.
3. The sensor output circuit produces a corresponding digital output state.

### When the optical path is blocked

1. The disc blocks the infrared light.
2. The amount of light reaching the receiver changes.
3. The sensor output circuit changes its digital output state.

When a slotted disc rotates, the optical path repeatedly changes between clear and blocked conditions.

This produces a sequence of digital HIGH and LOW states at the DO output.

These repeated changes form a digital pulse signal.

## 6. Hardware Connections

The sensor is connected to STM32F407 as follows:

 Sensor Pin                  STM32F407 Connection 
 VCC                         3.3V 
 GND                         GND 
 DO                          PB0 
 AO                          Not connected 

PB0 is selected because it is configured as an external interrupt input.

**Connection explanation:**

- VCC supplies power to the sensor.
- GND provides a common ground reference.
- DO sends the digital output signal to STM32.
- AO is not required for the current digital pulse-counting implementation.

## 7. GPIO and EXTI Configuration in STM32CubeIDE

PB0 is configured as an external interrupt input using STM32CubeMX.

### GPIO Configuration

 Configuration                       Setting 

 Pin                                  PB0 
 Mode                                 GPIO_EXTI0  Trigger Detection                    Rising Edge 
 Pull-up/Pull-down                    Pull-up 
 GPIO Speed                           Default 
 NVIC                                 EXTI0 enabled |

### Generated GPIO Configuration

```c
__HAL_RCC_GPIOB_CLK_ENABLE();

GPIO_InitStruct.Pin = GPIO_PIN_0;
GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
GPIO_InitStruct.Pull = GPIO_PULLUP;
HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
```

The EXTI0 interrupt is enabled through NVIC:

```c
HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
HAL_NVIC_EnableIRQ(EXTI0_IRQn);
```

### Interrupt Handler

The generated interrupt handler is present in `stm32f4xx_it.c`.

```c
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}
```

This forwards the interrupt to the HAL GPIO EXTI handler, which invokes the callback.

## 8. Program Implementation

The implementation is divided into separate header and source files.

### A. speed_sensor.h

This header file contains the function declarations.

```c
#ifndef INC_SPEED_SENSOR_H_
#define INC_SPEED_SENSOR_H_

#include "main.h"

void SpeedSensor_Init(void);
uint32_t SpeedSensor_GetPulseCount(void);
void SpeedSensor_ResetPulseCount(void);

#endif
```

### B. speed_sensor.c

This source file contains the pulse-counting logic.

```c
#include "speed_sensor.h"

static volatile uint32_t pulse_count = 0;

void SpeedSensor_Init(void)
{
    pulse_count = 0;
}

uint32_t SpeedSensor_GetPulseCount(void)
{
    return pulse_count;
}

void SpeedSensor_ResetPulseCount(void)
{
    pulse_count = 0;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_0)
    {
        pulse_count++;
    }
}
```

### Explanation of pulse-rate calculation

`HAL_GetTick()` provides the elapsed time in milliseconds.

1000 milliseconds is equal to one second.

The program checks whether at least 1000 milliseconds have elapsed.

When the condition becomes true, it reads the current pulse count.

The number of newly detected pulses is calculated by subtracting the previous pulse count from the current pulse count.

**Example:**

- Previous pulse count = 40
- Current pulse count = 55
- Time interval = 1 second

New pulses:

55 - 40 = 15 pulses

Therefore:

Pulse rate = 15 pulses per second (15 PPS).

After calculation, the previous count and previous time are updated for the next measurement interval.

## 9. Understanding RPM Calculation

RPM stands for Revolutions Per Minute.

PPR means Pulses Per Revolution.

If a disc contains 10 slots and one rising edge is counted for each slot, then:

1 revolution = 10 pulses.

Suppose the sensor detects 20 pulses in one second.

Number of revolutions per second:

20 / 10 = 2 revolutions per second.

Number of revolutions per minute:

2 × 60 = 120 RPM.

The general formula is:

RPM = (Pulses Per Second × 60) / PPR

**Note:** The actual RPM calculation has not yet been implemented or tested with the motor. It requires the actual disc's PPR and a rotating hardware test.

## 10. Program Execution Flow

1. STM32F407 initializes the GPIO and EXTI configuration.
2. The speed sensor software counter is initialized.
3. The optical sensor detects changes in its optical path.
4. The DO pin generates digital output transitions.
5. PB0 detects configured rising edges.
6. EXTI0 generates an interrupt.
7. HAL calls `HAL_GPIO_EXTI_Callback()`.
8. The pulse counter increments.
9. The main program checks the elapsed time.
10. After one second, the program calculates the new pulse count.
11. The pulse rate is updated in pulses per second.

## 11. Build and Testing

### Build Verification

The project was compiled successfully in STM32CubeIDE.

- Project Name: `EPS_Speed_Sensor_Interfacing`
- Microcontroller: STM32F407VGT6
- Build Status: Successful
- Errors: 0

### Hardware Testing

The sensor was connected to the STM32F407 using:

- VCC to 3.3V
- GND to GND
- DO to PB0

The sensor's optical path was manually blocked and unblocked to generate output changes.

The debugger was used to observe the pulse counter.

The `pulse_count` variable increased as interrupt events were detected.

The `pulse_rate_pps` variable was also observed changing during the running test.

### Test Results

- GPIO external interrupt configuration completed.
- Interrupt-based pulse counting implemented.
- Manual optical blocking and unblocking test performed.
- Pulse counter changes observed in the debugger.
- Pulse-rate calculation observed during testing.
- Actual motor RPM measurement is pending because the slotted disc and rotating motor test are not yet available.

## 12. Application in Automotive EPS

In an Electric Power Steering system, motor-speed monitoring can help the controller understand the motor's rotational behaviour.

Speed information can be used along with steering angle, torque and motor-current measurements for monitoring and diagnostics.

The speed sensor provides pulse information to the STM32 controller, which can process it to estimate motor speed.

This information can later be used for fault detection and monitoring functions in the EPS project.

## 13. Conclusion

The optical speed sensor was interfaced with the STM32F407 using the PB0 external interrupt.

The sensor's digital output was used to generate interrupt events, and the STM32 microcontroller counted the detected pulses.

A one-second time interval was implemented using `HAL_GetTick()` to calculate the pulse rate in pulses per second.

The basic interrupt-based pulse-counting implementation was built and tested using manual optical blocking and unblocking.

Actual motor RPM measurement will be completed after connecting the slotted disc and performing the rotating motor test.

## 14. References

1. STM32F407 Reference Manual (RM0090).
2. STM32F407 Datasheet.
3. STM32F4DISCOVERY Board User Manual.
4. Groove Coupler Speed Measuring Sensor Module product specifications.
5. STM32 HAL GPIO and EXTI documentation.