# HAL Code Explanation - AS5600 ADC Experiment

## 1. Project Description

The STM32F407 project reads the analog output of an AS5600 magnetic position sensor using ADC1.

The project uses STM32 HAL functions generated/configured through STM32CubeIDE.

## 2. Header Files

The main source file includes:

- main.h: Includes STM32 HAL definitions and application declarations.
- stdio.h: Standard input/output declarations. Included in the current project.
- string.h: String-handling declarations. Included in the current project.

The current code does not use printf() or string functions to transmit readings.

## 3. Peripheral Handles

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

These structures hold configuration and state information for ADC1 and USART2.

## 4. Variables

- adc_value: Stores the ADC digital result.
- voltage: Stores the calculated voltage estimate.
- steering_angle: Stores the scaled angle estimate.

These variables are declared volatile.

## 5. Initialization

HAL_Init() initializes the HAL library and basic system services.

SystemClock_Config() configures the system clock. The current configuration uses the internal HSI oscillator without enabling the PLL.

MX_GPIO_Init() initializes the configured GPIO resources.

MX_ADC1_Init() configures ADC1.

MX_USART2_UART_Init() initializes USART2.

## 6. ADC Reading Loop

The main loop performs the following operations:

### Start conversion

HAL_ADC_Start(&hadc1);

This starts an ADC conversion.

### Wait for conversion

HAL_ADC_PollForConversion(&hadc1, 100);

The program waits up to the specified timeout for the conversion to complete.

### Read ADC result

adc_value = HAL_ADC_GetValue(&hadc1);

The converted 12-bit result is stored in adc_value.

### Calculate voltage

voltage = (adc_value * 3.0f) / 4095.0f;

This uses an assumed 3.0 V reference value.

### Calculate scaled angle

steering_angle = (adc_value * 360.0f) / 4095.0f;

This is a simple full-scale mathematical mapping, not a calibrated sensor angle.

### Stop ADC and wait

HAL_ADC_Stop(&hadc1);
HAL_Delay(200);

The ADC is stopped and the program waits 200 ms before repeating.

## 7. Error Handling

If peripheral initialization fails, Error_Handler() disables interrupts and remains in an infinite loop.

## 8. Important Current Limitations

- USART2 is initialized, but HAL_UART_Transmit() is not used.
- No ADC readings are printed to a serial terminal by this version of main.c.
- The voltage formula assumes a 3.0 V reference.
- The angle calculation is not calibrated.
- The code does not yet implement sensor fault detection or EPS motor control.
