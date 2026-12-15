/*
 * speed_sensor.c
 *
 *  Created on: Dec 15, 2026
 *      Author: ghadi
 */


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

