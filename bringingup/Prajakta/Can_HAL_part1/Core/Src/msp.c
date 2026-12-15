/*
 * main_app_msp.c
 *
 *  Created on: Dec 11, 2026
 *      Author: desd
 */
#include "stm32f4xx_hal.h"

void HAL_MspDeInit(void)
{
  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_MspDeInit could be implemented in the user file
            1.set priority grouping
            of the arm cortex mx processor.


            2. Enable the required system exceptions of the arm cortex mx processor.

            3.configure the priority for the system exceptions.

   */
	  HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4 );

     SCB->SHCSR |= 0x7 <<16; //usg fault //bus fault and mem fault

}

 void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
	  GPIO_InitTypeDef gpio_uart;
  /* Prevent unused argument(s) compilation warning */

  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_UART_MspInit could be implemented in the user file
   */
  //1 enable the clock for usart
  __HAL_RCC_USART2_CLK_ENABLE();

  //2 pin muxing configurations
   gpio_uart.Pin = GPIO_PIN_2;
   gpio_uart.Mode =  GPIO_MODE_AF_PP  ;
   gpio_uart.Pull = GPIO_PULLUP;
   gpio_uart.Speed =  GPIO_SPEED_FREQ_LOW ;
   gpio_uart.Alternate =GPIO_AF7_USART2 ;
   HAL_GPIO_Init(GPIOA,&gpio_uart);
   gpio_uart.Pin = GPIO_PIN_3;
   HAL_GPIO_Init(GPIOA,&gpio_uart);


  //3 enable the IRQ and set up th epriority(NVIC settings)
   HAL_NVIC_EnableIRQ(  USART2_IRQn );
   HAL_NVIC_SetPriority(USART2_IRQn , 15, 0);
}

