/*
 * main_app.c
 *
 *  Created on: Dec 11, 2026
 *      Author: desd
 */
#include "stm32f4xx_hal.h"
#include "main.h"
#include "stm32f4xx_hal_uart.h"

void SystemClockConfig(void);
void UART_Init(void);
void Error_handler(void);
UART_HandleTypeDef huart2;
int main(void)
{
	HAL_Init();
	SystemClockConfig();

    UART_Init();



	return 0;
}

void SystemClockConfig(void)
{
	// only need when special clock settings.
	// for USB like application

}
void UART_Init(void)
{

	 huart2.Instance =  USART2 ;
	 huart2.Init.BaudRate = 115200;
	 huart2.Init.WordLength       = UART_WORDLENGTH_8B;
 	huart2.Init.StopBits         = UART_STOPBITS_1;
 	huart2.Init.Parity           = UART_PARITY_NONE;
 	huart2.Init.Mode             = UART_MODE_TX_RX;
 	huart2.Init.HwFlowCtl        = UART_HWCONTROL_NONE;
 	huart2.Init.OverSampling     = UART_OVERSAMPLING_16;

 	if(HAL_UART_Init(&huart2)!= HAL_OK){
 		Error_handler();
 	}
}
void Error_handler(void){
	while(1);


	}

