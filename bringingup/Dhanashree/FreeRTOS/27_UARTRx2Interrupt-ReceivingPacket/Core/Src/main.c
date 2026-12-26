/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "main.h"
#include "cmsis_os.h"
#include "uart.h"
#include "exti.h"
#include "adc.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int __io_putchar(int ch);

uint8_t btn_state;
uint32_t sensor_value;

#define STACK_SIZE 128
#define EXPECTED_PKT_LEN 5

static QueueHandle_t uart2_BytesReceived = NULL;

static int rxInProgress = 0;
static uint16_t rxLen = 0;
static uint8_t* rxBuff = NULL;
static uint16_t rxItr = 0;

void polledUartReceive(void *pvParameters);
void HandlerTask(void *pvParameters);
int32_t start_rx_interrupt(uint8_t* Buffer,uint_fast16_t Len);

static SemaphoreHandle_t rxDone = NULL;

int main(void)
{

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  //Create Semaphore
  rxDone = xSemaphoreCreateBinary();

  xTaskCreate(HandlerTask,
		  "uartPrintTask",
		  STACK_SIZE,
		  NULL,
		  tskIDLE_PRIORITY + 3,
		  NULL);
  uart2_BytesReceived = xQueueCreate(10,sizeof(char));

  vTaskStartScheduler();

  while (1)
  {

  }

}
//sets up an interrupt rx for USART2
int32_t start_rx_interrupt(uint8_t* Buffer,uint_fast16_t Len)
{
	if(!rxInProgress && (Buffer != NULL))
	{
		rxInProgress = 1;
		rxLen = Len;
		rxBuff = Buffer;
		rxItr = 0;

		USART2->CR1 |= 0x0020;	//Enable RX
		NVIC_SetPriority(USART2_IRQn,6);
		NVIC_EnableIRQ(USART2_IRQn);

		return 0;
	}
	return -1;
}

uint8_t rxData[EXPECTED_PKT_LEN];
char rxCode[50] = {0};

void HandlerTask(void *pvParameters)
{
	USART2_UART_RX_Init();

	for(int i=0 ;i < EXPECTED_PKT_LEN; i++)
	{
		rxData[i] = 0;
	}

	const TickType_t timeout = pdMS_TO_TICKS(5000); //Entire packet is expected to be return in this time.

	while(1)
	{
		start_rx_interrupt(rxData,EXPECTED_PKT_LEN);
		if(xSemaphoreTake(rxDone,timeout) == pdPASS)
		{
			if(EXPECTED_PKT_LEN == rxItr)
			{
				sprintf(rxCode,"received");
			}
			else
			{
				sprintf(rxCode,"Length mismatched");
			}
		}
		else
		{
			sprintf(rxCode,"timeout");
		}
	}
}

void USART2_IRQHandler(void)
{
	portBASE_TYPE xHigherPriorityTaskWoken = pdTRUE;
	if(USART2->SR & 0x0020)
	{
		uint8_t tempVal = (uint8_t) USART2->DR;
		if(rxInProgress)
		{
			rxBuff[rxItr++] = tempVal;
			if(rxItr == rxLen)
			{
				rxInProgress = 0;
				xSemaphoreGiveFromISR(rxDone,&xHigherPriorityTaskWoken);
			}
		}
	}
	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
