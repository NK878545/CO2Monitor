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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdbool.h>
#include "driver_cozir_interface.h"
#include "GUI_Paint.h"
#include "EPD_2in13_V4.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define IMAGESIZE ((EPD_2in13_V4_WIDTH % 8 == 0)? (EPD_2in13_V4_WIDTH / 8 ): (EPD_2in13_V4_WIDTH / 8 + 1)) * EPD_2in13_V4_HEIGHT
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c3;

UART_HandleTypeDef hlpuart1;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */
static cozir_handle_t gs_handle;        /**< cozir handle */
uint16_t co2_ppm;
UBYTE co2_monitor_image[IMAGESIZE];
uint8_t refresh_counter = 0;
uint8_t loop_counter = 0;
RTC_TimeTypeDef sTime;
RTC_DateTypeDef sDate;
char time_buf[8];
char date_buf[8];
bool is_display_empty = true;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C3_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_SPI1_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int _write(int fd, char* ptr, int len)
{
	HAL_StatusTypeDef hstatus;

	if (fd == 1 || fd == 2)
	{
		hstatus = HAL_UART_Transmit(&hlpuart1, (uint8_t *) ptr, len, HAL_MAX_DELAY);

		if(hstatus == HAL_OK)
		{
			return len;
		}

		else
		{
			return -1;
		}

	}

	return -1;
}


uint8_t sensor_init()
{
	uint8_t res;
    /* link functions */
    DRIVER_COZIR_LINK_INIT(&gs_handle, cozir_handle_t);
    DRIVER_COZIR_LINK_IIC_INIT(&gs_handle, cozir_interface_iic_init);
    DRIVER_COZIR_LINK_IIC_DEINIT(&gs_handle, cozir_interface_iic_deinit);
    DRIVER_COZIR_LINK_IIC_WRITE_COMMAND(&gs_handle, cozir_interface_iic_write_cmd);
    DRIVER_COZIR_LINK_IIC_READ_COMMAND(&gs_handle, cozir_interface_iic_read_cmd);
    DRIVER_COZIR_LINK_DELAY_MS(&gs_handle, cozir_interface_delay_ms);
    DRIVER_COZIR_LINK_DEBUG_PRINT(&gs_handle, cozir_interface_debug_print);

    /* cozir init */
    res = cozir_init(&gs_handle);

    if (res != 0)
    {
        printf("cozir: init failed.\n");

        return 1;
    }

    return 0;
}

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
  MX_I2C3_Init();
  MX_LPUART1_UART_Init();
  MX_SPI1_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  uint8_t res = sensor_init();

  if (res != 0)
  {
	  printf("Error, sensor init failed\r\n");
  }

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
	  HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

	  if ((sDate.WeekDay != RTC_WEEKDAY_SATURDAY && sDate.WeekDay != RTC_WEEKDAY_SUNDAY) && (sTime.Hours >= 8 && sTime.Hours < 20))
	  {
		  snprintf(time_buf, sizeof(time_buf), "%02d:%02d", sTime.Hours, sTime.Minutes);
		  snprintf(date_buf, sizeof(date_buf), "%02d/%02d", sDate.Date, sDate.Month);

		  /* activate sensor power supply */
		  HAL_GPIO_WritePin(COZ_PWR_GPIO_Port, COZ_PWR_Pin, GPIO_PIN_RESET);
		  HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 3, RTC_WAKEUPCLOCK_CK_SPRE_16BITS);
		  printf("entering stop2 and waiting for measurement to complete\r\n");
		  HAL_SuspendTick();
		  HAL_PWREx_EnterSTOP2Mode(PWR_STOPENTRY_WFI);
		  SystemClock_Config();
		  HAL_ResumeTick();
		  HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
		  HAL_Delay(1);
		  /* activate i2c pull ups */
		  HAL_GPIO_WritePin(COZ_PU_GPIO_Port, COZ_PU_Pin, GPIO_PIN_SET);
		  /* activate the i2c bus */
		  MX_I2C3_Init();
		  HAL_Delay(3800);
		  res = cozir_get_co2(&gs_handle, &co2_ppm);
		  printf("CO2: %u ppm\r\n", co2_ppm);
		  HAL_Delay(10);
		  /* deactivate sensor power supply */
		  HAL_GPIO_WritePin(COZ_PWR_GPIO_Port, COZ_PWR_Pin, GPIO_PIN_SET);
		  /* Deactivate i2c pull ups */
		  HAL_GPIO_WritePin(COZ_PU_GPIO_Port, COZ_PU_Pin, GPIO_PIN_RESET);
		  /* deactivate the i2c bus */
		  HAL_I2C_DeInit(&hi2c3);


		  if (is_display_empty == true)
		  {
			  Paint_NewImage(co2_monitor_image, EPD_2in13_V4_WIDTH, EPD_2in13_V4_HEIGHT, 90, WHITE);
			  Paint_SelectImage(co2_monitor_image);
			  Paint_Clear(WHITE);
			  Paint_DrawString_EN(0, 0, "CO2:    ppm", &Font24, BLACK, WHITE);
			  Paint_DrawString_EN(0, 24, "Date:", &Font24, BLACK, WHITE);
			  Paint_DrawString_EN(0, 48, "Time:", &Font24, BLACK, WHITE);
			  is_display_empty = false;
		  }

		  if (DEV_Module_Init() != 0)
		  {
			  printf("Error during display init");
		  }

		  if (refresh_counter == 0)
		  {
			  printf("Starting full refresh\r\n");
			  EPD_2in13_V4_Init();
			  Paint_ClearWindows(68, 0, 136, 23, WHITE);
			  Paint_ClearWindows(85, 24, 170, 71, WHITE);
			  Paint_DrawNum(68, 0, co2_ppm, &Font24, WHITE, BLACK);
			  Paint_DrawString_EN(85, 24, date_buf, &Font24, BLACK, WHITE);
			  Paint_DrawString_EN(85, 48, time_buf, &Font24, BLACK, WHITE);
			  //EPD_2in13_V4_Clear();
			  EPD_2in13_V4_Display(co2_monitor_image);
			  refresh_counter = 5;
		  }

		  else
		  {
			  printf("Starting partial refresh\r\n");
			  EPD_2in13_V4_Init_Fast();
			  send_image_to_backup_ram(co2_monitor_image);
			  Paint_ClearWindows(68, 0, 136, 23, WHITE);
			  Paint_ClearWindows(85, 24, 170, 71, WHITE);
			  Paint_DrawNum(68, 0, co2_ppm, &Font24, WHITE, BLACK);
			  Paint_DrawString_EN(85, 24, date_buf, &Font24, BLACK, WHITE);
			  Paint_DrawString_EN(85, 48, time_buf, &Font24, BLACK, WHITE);
			  EPD_2in13_V4_Display_Partial(co2_monitor_image);
			  refresh_counter --;
		  }

		  EPD_2in13_V4_Sleep();
		  DEV_Delay_ms(2000);
		  DEV_Module_Exit();

		  loop_counter ++;

		  if (loop_counter == 1)
		  {
			  EPD_2in13_V4_Init();
			  EPD_2in13_V4_Clear();
			  EPD_2in13_V4_Sleep();
			  DEV_Delay_ms(2000);
			  DEV_Module_Exit();
			  break;
		  }

		  HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 9, RTC_WAKEUPCLOCK_CK_SPRE_16BITS);
	  }

	  if (sDate.WeekDay == RTC_WEEKDAY_FRIDAY && sTime.Hours >= 20)
	  {
		  printf("wiping display for the weekend\r\n");
		  DEV_Module_Init();
		  EPD_2in13_V4_Init();
		  EPD_2in13_V4_Clear();
		  EPD_2in13_V4_Sleep();
		  DEV_Delay_ms(2000);
		  DEV_Module_Exit();
		  is_display_empty = true;
		  refresh_counter = 0;
	  }

	  printf("About to enter Stop2\r\n");
	  HAL_SuspendTick();
	  HAL_PWREx_EnterSTOP2Mode(PWR_STOPENTRY_WFI);
	  SystemClock_Config();
	  HAL_ResumeTick();
	  HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
	  HAL_Delay(1);
	  printf("Coming out of Stop2\r\n");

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

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE|RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enable MSI Auto calibration
  */
  HAL_RCCEx_EnableMSIPLLMode();
}

/**
  * @brief I2C3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C3_Init(void)
{

  /* USER CODE BEGIN I2C3_Init 0 */

  /* USER CODE END I2C3_Init 0 */

  /* USER CODE BEGIN I2C3_Init 1 */

  /* USER CODE END I2C3_Init 1 */
  hi2c3.Instance = I2C3;
  hi2c3.Init.Timing = 0x00100D14;
  hi2c3.Init.OwnAddress1 = 0;
  hi2c3.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c3.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c3.Init.OwnAddress2 = 0;
  hi2c3.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c3.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c3.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c3) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c3, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c3, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C3_Init 2 */

  /* USER CODE END I2C3_Init 2 */

}

/**
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

  /* USER CODE BEGIN LPUART1_Init 0 */

  /* USER CODE END LPUART1_Init 0 */

  /* USER CODE BEGIN LPUART1_Init 1 */

  /* USER CODE END LPUART1_Init 1 */
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 9600;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPUART1_Init 2 */

  /* USER CODE END LPUART1_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};
  RTC_AlarmTypeDef sAlarm = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutRemap = RTC_OUTPUT_REMAP_NONE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 11;
  sTime.Minutes = 43;
  sTime.Seconds = 0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  sDate.WeekDay = RTC_WEEKDAY_MONDAY;
  sDate.Month = RTC_MONTH_JUNE;
  sDate.Date = 15;
  sDate.Year = 26;

  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enable the Alarm A
  */
  sAlarm.AlarmTime.Hours = 8;
  sAlarm.AlarmTime.Minutes = 0;
  sAlarm.AlarmTime.Seconds = 0;
  sAlarm.AlarmTime.SubSeconds = 0;
  sAlarm.AlarmTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sAlarm.AlarmTime.StoreOperation = RTC_STOREOPERATION_RESET;
  sAlarm.AlarmMask = RTC_ALARMMASK_DATEWEEKDAY;
  sAlarm.AlarmSubSecondMask = RTC_ALARMSUBSECONDMASK_ALL;
  sAlarm.AlarmDateWeekDaySel = RTC_ALARMDATEWEEKDAYSEL_DATE;
  sAlarm.AlarmDateWeekDay = 1;
  sAlarm.Alarm = RTC_ALARM_A;
  if (HAL_RTC_SetAlarm_IT(&hrtc, &sAlarm, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, SPI_CS_Pin|RST_Pin|DC_Pin|COZ_PU_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(COZ_PWR_GPIO_Port, COZ_PWR_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : SPI_CS_Pin RST_Pin COZ_PWR_Pin DC_Pin
                           COZ_PU_Pin */
  GPIO_InitStruct.Pin = SPI_CS_Pin|RST_Pin|COZ_PWR_Pin|DC_Pin
                          |COZ_PU_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : BUSY_Pin COZ_RDY_Pin */
  GPIO_InitStruct.Pin = BUSY_Pin|COZ_RDY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
