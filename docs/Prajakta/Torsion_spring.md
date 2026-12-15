# TORSION SPRING
## Introduction
Torsion spring is used to calculate torque with spring stiffness and angle.
Electric Power Steering uses a torsion bar inside steering column as the torque sensor.
* The column is split into two shafts joined by a thin torsion bar.
* When a driver turns the wheel, the input shaft turns first. the wheels resist ,so the bar twists slightly.
* The sensor reads the angle between the two shafts and torque = K * angle.
  
Driver torque is usually about 1 to 3 Nm in normal driving and roughly 8 to 10 Nm at the extreme.
![Alt text](torsion_spring_stm32_diagram(1).svg)

## Objective
* Replace the commercial torque sensor with a torsion spring and a magnetic angle sensor.
* Understand the working principle of torque measurement using spring deflection.
* Interface the AS5600 magnetic angle sensor with STM32F407 over I2C.
* Calculate the twist angle between the input and output shafts.
* Calibrate the spring stiffness (k) using known weights on a lever arm.
* Calculate the torque in N·m using T = k × θ.

## Components 
* Torsion Spring | Mechanical torque sensing element.
* AS5600 | Measures angular displacement.
* STM32F407 | Calculates torque.
* OLED | Displays estimated torque.
* CAN Transceiver | Communicates calculated Data.

## Working Principle
A torsion spring twists in proportion to the torque applied to it, as long as it stays within its linear range:
T = k × θ
Where: 
* T = Applied torque(Nm)
* k = Torsional spring stiffness(Nm/rad)
* θ = Angular displacement(radians)

## Working flow
* Mount the spring between the two parts you want to measure torque between.
* Fix the magnet on one end of the spring and the sensor facing it on the other end , about 1 to 3mm part.
* Connect sensor
* Calibrate once, hang known weights on a lever arm, note the angle reading for each and find stiffness k.
* In Code read the angle substrct the resting angle and multiply by k = Torque.

## Application in Automotive EPS
* In an Electric Power Steering system, the driver's steering torque is the main input that decides how much assist the motor provides.
* The torque value from this sensor can be used together with steering angle, motor speed and motor-current measurements for monitoring and diagnostics in  the EPS project.
* A torsion spring with an angle sensor is a low-cost way to build a series-elastic torque sensor on a bench or model test rig. A commercial torque sensor is more accurate and is used on real vehicles, because a spring has hysteresis, temperature drift and limited linear range.

## Conclusion
A torsion spring and an AS5600 magnetic angle sensor were used in place of a commercial torque sensor. The STM32F407 reads the twist angle over I2C and calculates the steering torque using T = k × θ.

The spring stiffness must be calibrated with known weights before the torque values can be trusted. Hardware testing and calibration results will be added after the test rig is built.
