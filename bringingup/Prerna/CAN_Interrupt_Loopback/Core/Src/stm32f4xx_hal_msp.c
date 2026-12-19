/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file         stm32f4xx_hal_msp.c
  * @brief        MSP Initialization and De-Initialization
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
/* USER CODE END 0 */


/**
  * @brief Initializes the Global MSP.
  */
void HAL_MspInit(void)
{
    /* Enable system configuration controller clock */
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    /* Enable power controller clock */
    __HAL_RCC_PWR_CLK_ENABLE();
}


/**
  * @brief CAN MSP Initialization
  */
void HAL_CAN_MspInit(CAN_HandleTypeDef* hcan)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if(hcan->Instance == CAN1)
    {
        /* Enable CAN1 clock */
        __HAL_RCC_CAN1_CLK_ENABLE();

        /* Enable GPIOA clock */
        __HAL_RCC_GPIOA_CLK_ENABLE();

        /*
         * CAN1 GPIO Configuration
         *
         * PA11 ------> CAN1_RX
         * PA12 ------> CAN1_TX
         */

        GPIO_InitStruct.Pin = GPIO_PIN_11 | GPIO_PIN_12;

        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;

        GPIO_InitStruct.Pull = GPIO_NOPULL;

        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

        GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;

        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


        /* Enable CAN interrupts in NVIC */

        HAL_NVIC_SetPriority(CAN1_TX_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(CAN1_TX_IRQn);

        HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);

        HAL_NVIC_SetPriority(CAN1_SCE_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(CAN1_SCE_IRQn);
    }
}


/**
  * @brief CAN MSP De-Initialization
  */
void HAL_CAN_MspDeInit(CAN_HandleTypeDef* hcan)
{
    if(hcan->Instance == CAN1)
    {
        /* Disable CAN1 clock */
        __HAL_RCC_CAN1_CLK_DISABLE();

        /* De-initialize CAN1 pins */
        HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11 | GPIO_PIN_12);

        /* Disable CAN interrupts */
        HAL_NVIC_DisableIRQ(CAN1_TX_IRQn);
        HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
        HAL_NVIC_DisableIRQ(CAN1_SCE_IRQn);
    }
}


/**
  * @brief UART MSP Initialization
  */
void HAL_UART_MspInit(UART_HandleTypeDef* huart)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if(huart->Instance == USART2)
    {
        /* Enable USART2 clock */
        __HAL_RCC_USART2_CLK_ENABLE();

        /* Enable GPIOA clock */
        __HAL_RCC_GPIOA_CLK_ENABLE();

        /*
         * USART2 GPIO Configuration
         *
         * PA2 ------> USART2_TX
         * PA3 ------> USART2_RX
         */

        GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;

        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;

        GPIO_InitStruct.Pull = GPIO_NOPULL;

        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

        GPIO_InitStruct.Alternate = GPIO_AF7_USART2;

        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}


/**
  * @brief UART MSP De-Initialization
  */
void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{
    if(huart->Instance == USART2)
    {
        /* Disable USART2 clock */
        __HAL_RCC_USART2_CLK_DISABLE();

        /* De-initialize USART2 pins */
        HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2 | GPIO_PIN_3);
    }
}


/* USER CODE BEGIN 1 */
/* USER CODE END 1 */

