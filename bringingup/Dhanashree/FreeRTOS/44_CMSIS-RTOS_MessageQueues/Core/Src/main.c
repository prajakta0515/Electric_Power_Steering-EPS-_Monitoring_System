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
#include<stdbool.h>

#define STACK_SIZE	512

UART_HandleTypeDef huart2;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

int __io_putchar(int ch);

typedef uint32_t TaskProfiler_t;

TaskProfiler_t Orange_TaskProfiler,Red_TaskProfiler,Green_TaskProfiler,Blue_TaskProfiler;
TaskProfiler_t Timer_1_TaskProfiler,Timer_2_TaskProfiler;

void vOrangeLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vBlueLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);

osThreadId_t red_id,green_id,blue_id,orange_id;

osTimerId_t timer_1_id,timer_2_id;

void Timer1_Callback(void *arg);
void Timer2_Callback(void *arg);

const osMutexAttr_t uartMutexAttribs = {.name = "Uart Mutex"};

osMutexId_t uart_mut_id;

osMessageQueueId_t msg_queue_id;
const osMessageQueueAttr_t msgQueueAttribs = {.name = "Msg1 Queue"};

int main(void)
{

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  //Initialize kernel
  osKernelInitialize();

  timer_1_id = osTimerNew(Timer1_Callback,osTimerOnce,NULL,NULL);
  timer_2_id = osTimerNew(Timer2_Callback,osTimerOnce,NULL,NULL);

  //Create Threads
  osThreadAttr_t greenThreadAttribs = {.name = "GreenTasks",
		  	  	  	  	  	  	  	   .stack_size = STACK_SIZE,
									   .priority = osPriorityNormal};
  green_id = osThreadNew(vGreenLedControllerTask,NULL,&greenThreadAttribs);


  osThreadAttr_t blueThreadAttribs = {.name = "BlueTasks",
  		  	  	  	  	  	  	  	   .stack_size = STACK_SIZE,
  									   .priority = osPriorityNormal1};
  blue_id = osThreadNew(vBlueLedControllerTask,NULL,&blueThreadAttribs);



  osThreadAttr_t redThreadAttribs = {.name = "RedTasks",
  		  	  	  	  	  	  	  	   .stack_size = STACK_SIZE,
  									   .priority = osPriorityNormal2};
  red_id = osThreadNew(vRedLedControllerTask,NULL,&redThreadAttribs);


  osThreadAttr_t orangeThreadAttribs = {.name = "OrangeTasks",
  		  	  	  	  	  	  	  	   .stack_size = STACK_SIZE,
  									   .priority = osPriorityNormal3};
  orange_id = osThreadNew(vOrangeLedControllerTask,NULL,&orangeThreadAttribs);

  uart_mut_id = osMutexNew(&uartMutexAttribs);

  msg_queue_id = osMessageQueueNew(5,sizeof(uint16_t),&msgQueueAttribs);

  //Start Kernel
  osKernelStart();



  while (1)
  {

  }

}

void vRedLedControllerTask(void *pvParameters)
{
	int16_t valueToSend[1] = {2050};
	while(1)
	{
		Red_TaskProfiler++;
		osMessageQueuePut(msg_queue_id,&valueToSend,0,0);
		osDelay(100);

	}
}

void vBlueLedControllerTask(void *pvParameters)
{
	int32_t rcv_msg[1];
	int date;
	osTimerStart(timer_1_id,5000);//Set timer 1 period to 5000 ticks.
	osTimerStart(timer_2_id,1000);//Set timer 2 period to 1000 ticks.

	while(1)
	{
		Blue_TaskProfiler++;
		osMessageQueueGet(msg_queue_id,&rcv_msg,NULL,osWaitForever);
		date = rcv_msg[0];
		printf("The message received is:%d\n\r",date);
		osDelay(100);

	}
}
void vGreenLedControllerTask(void *pvParameters)
{
	while(1)
	{
		Green_TaskProfiler++;
		osMutexAcquire(uart_mut_id,osWaitForever);
		osMutexRelease(uart_mut_id);

		osDelay(100);
	}
}
void vOrangeLedControllerTask(void *pvParameters)
{
	int i;
	while(1)
	{
		Orange_TaskProfiler++;
		for(i=0;i<700000;i++)
		{

		}

	}
}

void Timer1_Callback(void *arg)
{
	Timer_1_TaskProfiler++;
}
void Timer2_Callback(void *arg)
{
	Timer_2_TaskProfiler++;
}
int USART2_write(int ch)
{
	while(! (USART2->SR & 0x0080))
	{

	}
	USART2->DR = (ch & 0xFF);
	return ch;
}

int __io_putchar(int ch)
{
	USART2_write(ch);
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
