/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "uart_dma_driver.h"
#include "lcd_i2c_driver.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */
UART_DMA_Handle uart_dma;
LCD_Handle lcd;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

  // Initialize drivers
  LCD_Init(&lcd, &hi2c1);
  UART_DMA_Init(&uart_dma, &huart2, &hdma_usart2_tx, NULL);

  LCD_Clear(&lcd);
  LCD_PrintAt(&lcd, 0, 0, " UART DMA Test ");
  LCD_DrawSeparator(&lcd, 1);
  LCD_PrintAt(&lcd, 2, 0, "Sending data via");
  LCD_PrintAt(&lcd, 3, 0, "UART2 @ 115200 baud");

  // Send startup message
  UART_DMA_Printf(&uart_dma, "\r\n========================================\r\n");
  UART_DMA_Printf(&uart_dma, "  STM32F091RC UART DMA Test\r\n");
  UART_DMA_Printf(&uart_dma, "  Baud Rate: 115200\r\n");
  UART_DMA_Printf(&uart_dma, "  Date: November 7, 2025\r\n");
  UART_DMA_Printf(&uart_dma, "========================================\r\n\r\n");

  HAL_Delay(2000);

  LCD_Clear(&lcd);
  LCD_PrintAt(&lcd, 0, 0, "  UART DMA Active  ");
  LCD_DrawSeparator(&lcd, 1);

  uint32_t message_count = 0;
  uint32_t last_send = 0;
  uint32_t demo_mode = 0;
  float simulated_temp = 20.0f;
  uint8_t simulated_humidity = 50;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    // Send different types of messages every 2 seconds
        if (HAL_GetTick() - last_send >= 2000) {
            last_send = HAL_GetTick();
            message_count++;

            // Cycle through different message types
            demo_mode = (message_count - 1) % 5;

            switch (demo_mode) {
                case 0:
                    // Simple info message
                    UART_LogInfo(&uart_dma, "System operational");
                    LCD_PrintAt(&lcd, 2, 0, "Mode: Info Message  ");
                    LCD_PrintAt(&lcd, 3, 0, "Check serial term.  ");
                    break;

                case 1:
                    // Warning message
                    UART_LogWarning(&uart_dma, "Simulated warning condition");
                    LCD_PrintAt(&lcd, 2, 0, "Mode: Warning       ");
                    LCD_PrintAt(&lcd, 3, 0, "Check serial term.  ");
                    break;

                case 2:
                    // Error message
                    UART_LogError(&uart_dma, "Simulated error for testing");
                    LCD_PrintAt(&lcd, 2, 0, "Mode: Error Message ");
                    LCD_PrintAt(&lcd, 3, 0, "Check serial term.  ");
                    break;

                case 3:
                    // Data logging with values
                    simulated_temp += 0.5f;
                    simulated_humidity = (simulated_humidity + 1) % 100;

                    UART_LogData(&uart_dma, "Temperature", simulated_temp);
                    HAL_Delay(50); // Small delay between transmissions
                    UART_LogData(&uart_dma, "Humidity", (float)simulated_humidity);

                    LCD_PrintAt(&lcd, 2, 0, "Mode: Sensor Data   ");
                    char buffer[21];
                    snprintf(buffer, sizeof(buffer), "T:%.1fC H:%d%%",
                             simulated_temp, simulated_humidity);
                    LCD_PrintAt(&lcd, 3, 0, buffer);
                    break;

                case 4:
                    // Formatted data with timestamp
                    UART_DMA_Printf(&uart_dma,
                        "[%05d] Msg Count: %lu | Uptime: %lu sec | Free RAM: OK\r\n",
                        message_count, message_count, HAL_GetTick() / 1000);

                    LCD_PrintAt(&lcd, 2, 0, "Mode: Formatted     ");
                    snprintf(buffer, sizeof(buffer), "Count: %lu", message_count);
                    LCD_PrintAt(&lcd, 3, 0, buffer);
                    break;
            }

            // Show transmission status
            if (!UART_DMA_IsTxBusy(&uart_dma)) {
                LCD_PrintAt(&lcd, 0, 17, "[OK]");
            } else {
                LCD_PrintAt(&lcd, 0, 16, "[BUSY]");
            }
        }

        // Blink indicator on LCD
        static uint32_t blink_timer = 0;
        static bool blink_state = false;
        if (HAL_GetTick() - blink_timer >= 500) {
            blink_timer = HAL_GetTick();
            blink_state = !blink_state;

            if (blink_state) {
                LCD_PrintCustomChar(&lcd, CHAR_ARROW_RIGHT);
            } else {
                LCD_PrintAt(&lcd, 1, 0, " ");
            }
        }

        HAL_Delay(10);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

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
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2|RCC_PERIPHCLK_I2C1;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00201D2B;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Ch2_3_DMA2_Ch1_2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Ch2_3_DMA2_Ch1_2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Ch2_3_DMA2_Ch1_2_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// UART TX Complete Callback
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART2) {
    UART_DMA_TxCompleteCallback(&uart_dma);
  }
}

/* USER CODE END 4 */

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
