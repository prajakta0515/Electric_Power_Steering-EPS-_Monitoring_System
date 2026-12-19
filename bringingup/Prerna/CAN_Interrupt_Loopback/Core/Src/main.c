#include "main.h"
#include <stdio.h>
#include <string.h>

CAN_HandleTypeDef hcan1;
UART_HandleTypeDef huart2;

/* Function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN1_Init(void);
static void MX_USART2_UART_Init(void);

void CAN1_TX(void);
void CAN_Filter_Config(void);


/* MAIN FUNCTION */
int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();

    MX_CAN1_Init();

    MX_USART2_UART_Init();


    /* Test UART */
    char test_msg[] = "UART IS WORKING\r\n";

    HAL_UART_Transmit(&huart2,
                      (uint8_t*)test_msg,
                      strlen(test_msg),
                      HAL_MAX_DELAY);


    /* Configure CAN filter */
    CAN_Filter_Config();


    /* Enable CAN interrupts */
    if(HAL_CAN_ActivateNotification(&hcan1,
          CAN_IT_TX_MAILBOX_EMPTY |
          CAN_IT_RX_FIFO0_MSG_PENDING |
          CAN_IT_BUSOFF) != HAL_OK)
    {
        Error_Handler();
    }


    /* Start CAN */
    if(HAL_CAN_Start(&hcan1) != HAL_OK)
    {
        Error_Handler();
    }


    /* Transmit CAN message */
    CAN1_TX();


    /* Main loop */
    while(1)
    {
        /* CAN transmission and reception handled by interrupts */
    }
}


/* SYSTEM CLOCK CONFIGURATION */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;

    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                           FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}


/* CAN1 INITIALIZATION */
static void MX_CAN1_Init(void)
{
    hcan1.Instance = CAN1;

    /* PCLK1 = 16 MHz */
    /* Prescaler = 2 */
    /* Total TQ = 1 + 13 + 2 = 16 */
    /* Bitrate = 16 MHz / (2 * 16) = 500 kbps */

    hcan1.Init.Prescaler = 2;

    hcan1.Init.Mode = CAN_MODE_LOOPBACK;

    hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
    hcan1.Init.TimeSeg1 = CAN_BS1_13TQ;
    hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;

    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.AutoBusOff = DISABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.AutoRetransmission = DISABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;

    if(HAL_CAN_Init(&hcan1) != HAL_OK)
    {
        Error_Handler();
    }
}


/* USART2 INITIALIZATION */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;

    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    if(HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}


/* CAN FILTER CONFIGURATION */
void CAN_Filter_Config(void)
{
    CAN_FilterTypeDef can_filter = {0};

    can_filter.FilterActivation = ENABLE;

    can_filter.FilterBank = 0;

    can_filter.FilterFIFOAssignment = CAN_RX_FIFO0;

    can_filter.FilterIdHigh = 0;
    can_filter.FilterIdLow = 0;

    can_filter.FilterMaskIdHigh = 0;
    can_filter.FilterMaskIdLow = 0;

    can_filter.FilterMode = CAN_FILTERMODE_IDMASK;

    can_filter.FilterScale = CAN_FILTERSCALE_32BIT;

    can_filter.SlaveStartFilterBank = 14;

    if(HAL_CAN_ConfigFilter(&hcan1, &can_filter) != HAL_OK)
    {
        Error_Handler();
    }
}


/* CAN TRANSMISSION FUNCTION */
void CAN1_TX(void)
{
    CAN_TxHeaderTypeDef TxHeader;

    uint32_t TxMailbox;

    uint8_t our_message[5] = {'H','E','L','L','O'};

    TxHeader.DLC = 5;

    TxHeader.StdId = 0x65D;

    TxHeader.IDE = CAN_ID_STD;

    TxHeader.RTR = CAN_RTR_DATA;

    TxHeader.TransmitGlobalTime = DISABLE;

    if(HAL_CAN_AddTxMessage(&hcan1,
                            &TxHeader,
                            our_message,
                            &TxMailbox) != HAL_OK)
    {
        Error_Handler();
    }
}


/* TX MAILBOX 0 CALLBACK */
void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance == CAN1)
    {
        char msg[] = "Message Transmitted: M0\r\n";

        HAL_UART_Transmit(&huart2,
                          (uint8_t*)msg,
                          strlen(msg),
                          HAL_MAX_DELAY);

        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    }
}


/* TX MAILBOX 1 CALLBACK */
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance == CAN1)
    {
        char msg[] = "Message Transmitted: M1\r\n";

        HAL_UART_Transmit(&huart2,
                          (uint8_t*)msg,
                          strlen(msg),
                          HAL_MAX_DELAY);
    }
}


/* TX MAILBOX 2 CALLBACK */
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance == CAN1)
    {
        char msg[] = "Message Transmitted: M2\r\n";

        HAL_UART_Transmit(&huart2,
                          (uint8_t*)msg,
                          strlen(msg),
                          HAL_MAX_DELAY);
    }
}


/* RX FIFO0 CALLBACK */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance == CAN1)
    {
        CAN_RxHeaderTypeDef RxHeader;

        uint8_t rcvd_msg[9] = {0};

        char msg[60];

        if(HAL_CAN_GetRxMessage(hcan,
                                CAN_RX_FIFO0,
                                &RxHeader,
                                rcvd_msg) != HAL_OK)
        {
            Error_Handler();
        }

        snprintf(msg,
                 sizeof(msg),
                 "Message Received: %.*s\r\n",
                 (int)RxHeader.DLC,
                 (char*)rcvd_msg);

        HAL_UART_Transmit(&huart2,
                          (uint8_t*)msg,
                          strlen(msg),
                          HAL_MAX_DELAY);
    }
}


/* CAN ERROR CALLBACK */
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
    if(hcan->Instance == CAN1)
    {
        char msg[] = "CAN Error Happened\r\n";

        HAL_UART_Transmit(&huart2,
                          (uint8_t*)msg,
                          strlen(msg),
                          HAL_MAX_DELAY);
    }
}


/* GPIO INITIALIZATION */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}


/* ERROR HANDLER */
void Error_Handler(void)
{
    __disable_irq();

    while(1)
    {
    }
}
