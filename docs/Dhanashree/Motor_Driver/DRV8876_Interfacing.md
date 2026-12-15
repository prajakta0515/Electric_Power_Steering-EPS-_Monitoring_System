# DRV8876 Motor Driver Interfacing

**Project:** Electric Power Steering (EPS) Monitoring System

**Microcontroller:** STM32F407VGT6

**Motor Driver:** DRV8876 Single Brushed DC Motor Driver Carrier

## 1. Introduction
The DRV8876 is a brushed DC motor driver developed by Texas Instruments. It integrates an H-Bridge circuit that allows a brushed DC motor to operate in both forward and reverse directions.

The motor driver acts as an interface between the microcontroller and the DC motor. Since the STM32F407VGT6 cannot directly supply the current required to drive the motor, an external motor driver is used.

In this project, the DRV8876 is used to control the DC motor in the Electric Power Steering (EPS) system.

The STM32F407VGT6 generates control signals that are provided to the DRV8876. Based on these signals, the driver controls the motor's direction and speed.

**Main functions:**

- Controls the direction of DC motor rotation.

- Controls motor speed using PWM signals.

- Provides an interface between the microcontroller and the motor.

- Includes integrated protection features to protect the driver under specified fault conditions.

## 2. Technical Specifications
The following table summarizes the technical specifications of the DRV8876 motor driver and its Pololu QFN carrier board.

| Parameter | Specification |
|---|---|
| Manufacturer of IC | Texas Instruments |
| Motor Driver IC | DRV8876 |
| Package | VQFN (QFN), 16-pin |
| Motor Channels | 1 |
| Motor Supply Voltage (VM) | 4.5 V – 37 V |
| Peak Output Current (IC rating) | 3.5 A |
| Continuous Output Current (QFN carrier) | 1.1 A |
| Default Peak Current Limit (Carrier) | Approximately 2 A |
| Maximum PWM Frequency | 100 kHz |
| Logic Input Voltage | 1.8 V – 5.5 V |
| Current Sensing | Integrated current sensing |
| Current Sense Feedback | 2.49 V/A |
| Control Modes | PH/EN, PWM and Independent Half-Bridge |
| Protection Features | Undervoltage, overcurrent and overtemperature protection |
| Reverse Voltage Protection | Available on carrier board |

**2.1 Operating Voltage**

The DRV8876 operates with a motor supply voltage ranging from 4.5 V to 37 V.

**2.2 Current Capability**

The DRV8876 IC supports a peak output current of 3.5 A. However, the Pololu QFN carrier board supports a continuous output current of 1.1 A under its specified thermal conditions.

The carrier board has a default current limit of approximately 2 A.

**2.3 PWM Control**

The motor speed can be controlled using Pulse Width Modulation (PWM). The maximum supported PWM frequency is 100 kHz.

**2.4 Protection Features**

The driver includes the following protection features:

- Undervoltage Lockout (UVLO)

- Overcurrent Protection (OCP)

- Thermal Shutdown (TSD)

- Charge Pump Undervoltage Protection (CPUV)

The carrier board also provides reverse-voltage protection.

## 3. Pin Configuration
### 3.1 DRV8876 IC Pin Configuration
### 3.2 Pololu DRV8876 Carrier Board Pin Configuration

## 4. Operating Modes

## 5. STM32F407VGT6 Interfacing

## 6. Hardware Connections

## 7. Working Principle

## 8. STM32 Interfacing Code

## 9. Testing and Verification

## 10. References
