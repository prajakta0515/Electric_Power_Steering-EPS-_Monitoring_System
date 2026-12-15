/*
 * speed_sensor.h
 *
 *  Created on: Dec 15, 2026
 *      Author: ghadi
 */

#ifndef INC_SPEED_SENSOR_H_
#define INC_SPEED_SENSOR_H_

#include "main.h"

void SpeedSensor_Init(void);
uint32_t SpeedSensor_GetPulseCount(void);
void SpeedSensor_ResetPulseCount(void);

#endif /* INC_SPEED_SENSOR_H_ */
