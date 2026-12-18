# CAN Interfacing with STM32F407VGT6 Microcontroller

## 1. Introduction

Controller Area Network (CAN) is a communication protocol used in automotive systems. It allows multiple electronic control units (ECUs) to exchange data reliably.

In our Electric Power Steering (EPS) project, CAN communication is used to exchange information between two STM32F407VGT6 boards.

## 2. Objective of Testing

The main objective of this test was to check whether CAN communication could be established successfully using the STM32F407VGT6.

The test was performed to:

- Verify CAN transmission and reception.
- Check whether messages could be exchanged successfully.
- Understand CAN communication before integrating both ECUs.
- Confirm that the communication setup works for our EPS project.

## 3. Testing Procedure

1. Configured the CAN peripheral of the STM32F407VGT6.
2. Enabled CAN Loopback Mode.
3. Prepared a CAN message with the required identifier and data.
4. Transmitted the CAN message.
5. Received the transmitted message through the same STM32 CAN peripheral.
6. Used UART to monitor the transmission and reception information.

## 4. Test Results and Observations

CAN Loopback Mode was used to test internal CAN communication on a single STM32 board.

The transmitted CAN message was expected to be received by the same CAN peripheral. The received identifier and data were checked against the transmitted message.

**Testing Status:** Update based on the actual UART output and received message.

Successful transmission and reception in loopback mode will confirm the basic CAN peripheral configuration. However, communication between two separate STM32 boards still needs to be tested.

## 5. Conclusion

CAN Loopback testing provides an initial verification of the STM32F407VGT6 CAN peripheral. It helps confirm the basic transmission and reception process before proceeding to communication between two separate STM32 boards in the EPS project.
