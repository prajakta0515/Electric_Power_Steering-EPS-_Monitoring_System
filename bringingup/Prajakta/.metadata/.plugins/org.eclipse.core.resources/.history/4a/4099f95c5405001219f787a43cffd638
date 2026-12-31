/* USER CODE BEGIN Header */
/**
  ******************************************************************************
- @file           : main.c
- @brief          : Main program body
  ******************************************************************************
- @attention
  *
- Copyright (c) STMicroelectronics.
- All rights reserved.
  *
- This software is licensed under terms that can be found in the LICENSE file
- in the root directory of this software component.
- If no LICENSE file comes with this software, it is licensed under RAD-style
- terms.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef uint32_t TaskProfiler;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LED_TASK_STACK_WORDS   100U
#define LED_TASK_PRIORITY      1U
#define BUSY_DELAY_ITERATIONS  100000
#define SUSPEND_THRESHOLD      50U
#define RESUME_THRESHOLD       50U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
TaskHandle_t blue_handle  = NULL;
TaskHandle_t red_handle   = NULL;
TaskHandle_t green_handle = NULL;

TaskProfiler blueTaskProfiler  = 0;
TaskProfiler redTaskProfiler   = 0;
TaskProfiler greenTaskProfiler = 0;

uint32_t green_priority  = 0;
uint32_t suspend_monitor = 0;
uint32_t resume_monitor  = 0;
volatile bool suspended  = false;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
void vBlueLEDControllerTask(void *pvParameters);
void vRedLEDControllerTask(void *pvParameters);
void vGreenLEDControllerTask(void *pvParameters);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int __io_putchar(int ch)
{
  uint8_t c = (uint8_t)ch;
  HAL_UART_Transmit(&huart2, &c, 1, HAL_MAX_DELAY);
  return ch;
}
/* USER CODE END 0 */

/**
- @brief  The application entry point.
- @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  /* Note: printf() can fail under FreeRTOS if newlib reentrancy / heap isn't configured. */
  xTaskCreate(vBlueLEDControllerTask,  "Blue LED Controller",  LED_TASK_STACK_WORDS, NULL, LED_TASK_PRIORITY, &blue_handle);
  xTaskCreate(vRedLEDControllerTask,   "Red LED Controller",   LED_TASK_STACK_WORDS, NULL, LED_TASK_PRIORITY, &red_handle);
  xTaskCreate(vGreenLEDControllerTask, "Green LED Controller", LED_TASK_STACK_WORDS, NULL, LED_TASK_PRIORITY, &green_handle);

  vTaskStartScheduler();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
- @brief  System Clock Configuration
- @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
- in the RCC_OscInitTypeDef structure.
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
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
- @brief USART2 Initialization Function
- @param None
- @retval None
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
- @brief GPIO Initialization Function
- @param None
- @retval None
  */
static void MX_GPIO_Init(void)
{
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
}

/* USER CODE BEGIN 4 */
void vBlueLEDControllerTask(void *pvParameters)
{
  (void)pvParameters;

  for (;;)
  {
    blueTaskProfiler++;
    for (volatile int i = 0; i < BUSY_DELAY_ITERATIONS; i++)
    {
    }
  }
}

void vRedLEDControllerTask(void *pvParameters)
{
  (void)pvParameters;

  for (;;)
  {
    redTaskProfiler++;
    for (volatile int i = 0; i < BUSY_DELAY_ITERATIONS; i++)
    {
    }

    suspend_monitor++;
    if (suspend_monitor >= SUSPEND_THRESHOLD)
    {
      suspended = true;
      suspend_monitor = 0;
      vTaskSuspend(NULL);
    }
  }
}

void vGreenLEDControllerTask(void *pvParameters)
{
  (void)pvParameters;

  for (;;)
  {
    greenTaskProfiler++;
    for (volatile int i = 0; i < BUSY_DELAY_ITERATIONS; i++)
    {
    }

    if (suspended)
    {
      resume_monitor++;
      if (resume_monitor >= RESUME_THRESHOLD)
      {
        vTaskResume(red_handle);
        resume_monitor = 0;
        suspended = false;
      }
    }
  }
}
/* USER CODE END 4 */

/**
- @brief  Period elapsed callback in non blocking mode
- @note   This function is called when TIM11 interrupt took place, inside
-         HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to
-         increment a global variable "uwTick" used as application time base.
- @param  htim : TIM handle
- @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM11)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
- @brief  This function is executed in case of error occurrence.
- @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
- @brief  Reports the name of the source file and the source line number
-         where the assert_param error has occurred.
- @param  file: pointer to the source file name
- @param  line: assert_param error line source number
- @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
