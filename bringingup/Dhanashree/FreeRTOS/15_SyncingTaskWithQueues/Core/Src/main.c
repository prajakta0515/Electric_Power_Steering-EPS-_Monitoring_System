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

UART_HandleTypeDef huart2;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

typedef uint8_t TaskProfiler;

TaskProfiler BlueTaskProfiler,RedTaskProfiler,GreenTaskProfiler;

void SenderTask1(void *pvParameters);
void SenderTask2(void *pvParameters);

void ReceiverTask(void *pvParameters);

TaskHandle_t sender_handle,receiver_handle;

QueueHandle_t yearQueue;

int __io_putchar(int ch);

int main(void)
{

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  yearQueue = xQueueCreate(5,sizeof(int32_t));

  xTaskCreate(SenderTask1,"Sender Task",100,NULL,1,&sender_handle);
  xTaskCreate(SenderTask2,"Sender Task",100,NULL,1,&sender_handle);
  xTaskCreate(ReceiverTask,"Receiver Task",100,NULL,1,&receiver_handle);

  vTaskStartScheduler();

  //Create a receiver task of higher priority.
  vTaskCreate(ReceiverTask,
  		  "Receiver Task",
  		  100,
  		  NULL,
  		  2,
  		  &sender_handle);

  //Create two sender task of same priority lower than receiver task priority.
  vTaskCreate(SenderTask1,
		  "Sender Task",
		  100,
		  NULL,
		  1,
		  &receiver_handle);

  vTaskCreate(SenderTask2,
  		  "Sender Task",
  		  100,
  		  NULL,
  		  1,
  		  &receiver_handle);

  while (1)
  {
  }

}

void SenderTask1(void *pvParameters)
{
	int32_t value_to_send = 2050;
	BaseType_t qStatus;

	while(1)
	{
		qStatus = xQueueSend(yearQueue,&value_to_send,0);
		if(qStatus != pdPASS)
		{
			printf("Error! Data could not be sent!\n\r");
		}

		for(int i=0;i<100000;i++)
		{

		}
	}
}
void SenderTask2(void *pvParameters)
{
	int32_t value_to_send = 5050;
	BaseType_t qStatus;

	while(1)
	{
		qStatus = xQueueSend(yearQueue,&value_to_send,0);
		if(qStatus != pdPASS)
		{
			printf("Error! Data could not be sent!\n\r");
		}

		for(int i=0;i<100000;i++)
		{

		}
	}
}
void ReceiverTask(void *pvParameters)
{
	int32_t value_received;
	const TickType_t wait_time = pdMS_TO_TICKS(100);
	BaseType_t qStatus;

	while(1)
	{
		qStatus = xQueueReceive(yearQueue,&value_received,wait_time);
		if(qStatus == pdPASS)
		{
			printf("Value received is:%ld...\r\n",value_received);
		}
		else
		{
			//printf("Error: Could not receive data...\r\n",value_received);
		}
	}
}
int uart2_write(int ch)
{
	while(!(UART4->SR &0x0080))
	{

	}
	UART4->DR = (ch & 0xFF);

	return ch;
}
int __io_putchar(int ch)
{
	uart2_write(ch);
	return ch;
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
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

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
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
