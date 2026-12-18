/*
 * i2c_driver.h
 *
 *  Created on: Dec 19, 2026
 *      Author: desd
 */

#ifndef STM32F4XX_HAL_DRIVER_INC_I2C_DRIVER_H_
#define STM32F4XX_HAL_DRIVER_INC_I2C_DRIVER_H_

#include <stdint.h>
#include"stm32f4xx.h"

// SCL mode standard or fast i set it to standard
#define I2C_SCL_SPEED_SM 100000U

//ACK Control

#define I2C_ACK_ENABLE 1U
#define I2C_ACK_DISABLE 0U

//repated start control
#define I2C_SR_DISABLE 0U  //for stop at the end
#define I2C_SR_ENABLE 1U

typedef enum
{
	I2C_OK =0,
	I2C_ERR_TIMEOUT,
	I2C_ERR_NACK
}I2C_Status_t;

typedef struct {
	uint32_t I2C_SCLSpeed;
	uint32_t I2C_OwnAddress;
	uint32_t I2C_ACKControl;
}I2C_Config_t;

typedef struct {
	I2C_TypeDef *pI2Cx;           //pointer to i2c peripheral
	I2C_Config_t I2C_Config;     //configuration of that peripheral
}I2C_Handle_t;

void I2C_Init(I2C_Handle_t *pHandle);
void I2C_DeInit(I2C_TypeDef *pI2Cx);
void I2C_Recover (I2C_Handle_t *pHandle);

I2C_Status_t I2C_MasterSendData(I2C_Handle_t *pHandle,const uint8_t *pTx, uint32_t len, uint8_t slaveAddr, uint8_t repeatedStart);
I2C_Status_t I2C_MasterReceiveData(I2C_Handle_t *pHandle, uint8_t *pRx, uint32_t len, uint8_t slaveAddr);
#endif /* STM32F4XX_HAL_DRIVER_INC_I2C_DRIVER_H_ */
