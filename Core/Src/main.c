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
#include "main.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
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
#define SYS_CLOCK_FREQ_50_MHZ 50
#define SYS_CLOCK_FREQ_84_MHZ 84
#define SYS_CLOCK_FREQ_120_MHZ 120
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
char msg[100];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(uint8_t clock_freq);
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
  SystemClock_Config(SYS_CLOCK_FREQ_50_MHZ);

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  //Print HSE frequency
  memset(msg, 0, sizeof(msg));
  sprintf(msg, "SYSCLK: %ld Hz\r\n", HAL_RCC_GetSysClockFreq());
  HAL_UART_Transmit(&huart1, (uint8_t *) msg, strlen(msg), HAL_MAX_DELAY);

  //Print AHB clock frequency
  memset(msg, 0, sizeof(msg));
  sprintf(msg, "HCLK: %ld Hz\r\n", HAL_RCC_GetHCLKFreq());
  HAL_UART_Transmit(&huart1, (uint8_t *) msg, strlen(msg), HAL_MAX_DELAY);

  //Print APB1 clock frequency
  memset(msg, 0, sizeof(msg));
  sprintf(msg, "HCLK: %ld Hz\r\n", HAL_RCC_GetPCLK1Freq());
  HAL_UART_Transmit(&huart1, (uint8_t *) msg, strlen(msg), HAL_MAX_DELAY);

  //Print APB2 clock frequency
  memset(msg, 0, sizeof(msg));
  sprintf(msg, "HCLK: %ld Hz\r\n", HAL_RCC_GetPCLK2Freq());
  HAL_UART_Transmit(&huart1, (uint8_t *) msg, strlen(msg), HAL_MAX_DELAY);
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
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(uint8_t clock_freq)
{
  RCC_OscInitTypeDef osc_init = {0};
  RCC_ClkInitTypeDef clk_init = {0};

  uint32_t flash_latency = 0;

  //Configure System Clock
  osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  osc_init.HSIState = RCC_HSI_ON;
  osc_init.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  osc_init.PLL.PLLState = RCC_PLL_ON;
  osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSI;

  //configure the PLL
  switch (clock_freq) {
    case SYS_CLOCK_FREQ_50_MHZ:
      osc_init.PLL.PLLM = 16;
      osc_init.PLL.PLLN = 100;
      osc_init.PLL.PLLP = 2;
      osc_init.PLL.PLLQ = 2;

      flash_latency = FLASH_LATENCY_1;

      //Configure peripheral buses clocks
      clk_init.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                   |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
      clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
      clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
      clk_init.APB1CLKDivider = RCC_HCLK_DIV2;//divide by 2 because APB1 <=45 MHz
      clk_init.APB2CLKDivider = RCC_HCLK_DIV2; //divide by 2 because APB2 <= 90 MHz
      break;
    case SYS_CLOCK_FREQ_84_MHZ:
      osc_init.PLL.PLLM = 16;
      osc_init.PLL.PLLN = 168;
      osc_init.PLL.PLLP = 2;
      osc_init.PLL.PLLQ = 2;

      flash_latency = FLASH_LATENCY_2;

      //Configure peripheral buses clocks
      clk_init.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                   |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
      clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
      clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
      clk_init.APB1CLKDivider = RCC_HCLK_DIV2;//divide by 2 because APB1 <=45 MHz
      clk_init.APB2CLKDivider = RCC_HCLK_DIV2; //divide by 2 because APB2 <= 90 MHz
      break;
    case SYS_CLOCK_FREQ_120_MHZ:
      osc_init.PLL.PLLM = 16;
      osc_init.PLL.PLLN = 240;
      osc_init.PLL.PLLP = 2;
      osc_init.PLL.PLLQ = 2;

      flash_latency = FLASH_LATENCY_3;

      //Configure peripheral buses clocks
      clk_init.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                   |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
      clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
      clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
      clk_init.APB1CLKDivider = RCC_HCLK_DIV4;//divide by 4 because APB1 <=45 MHz
      clk_init.APB2CLKDivider = RCC_HCLK_DIV2; //divide by 2 because APB2 <= 90 MHz
      break;
    default: return;
  }

  if (HAL_RCC_OscConfig(&osc_init) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_RCC_ClockConfig(&clk_init, flash_latency) != HAL_OK)
  {
    Error_Handler();
  }

  //Systick configuration
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
}

/* USER CODE BEGIN 4 */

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
