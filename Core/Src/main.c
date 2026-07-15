/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "adc.h"
#include "dma.h"
#include "fdcan.h"
#include "i2c.h"
#include "memorymap.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "math.h"
#include <stdio.h>
#include <stdlib.h>
#include "global_variables.h"
#include "stdbool.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

MCU 	 master;
LTC6811  slave_array[16];
BMS_info bms;

PDUinfo pdu;

TDKinfo tdk;
DACinfo dacInfo;
PCGinfo pcg;
PIinfo  pi;

MCP4725 dac1;
MCP4725 dac2;

PIDController pid1;
PIDController pid2;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* Variable flags that allow LTC6811 to make ADC conversions
 * or read from respective register after an appropriate interval */

uint16_t pecErrors[16];

uint8_t first_volt_measurement_taken = 0, first_temp_measurement_taken = 0, ADC_Ready = 0, reg_locked = 0;

uint8_t CURRENT_CONTROLLER = 0;

uint8_t SHARING = 0;

/* Timing Variables for Error Handling of the BMS */

uint32_t no_overvoltage_time;
uint32_t no_undervoltage_time;
uint32_t no_overvoltage_flag_time;
uint32_t no_undervoltage_flag_time;
uint32_t no_overcurrent_time;
uint32_t no_overtemperature_time;
uint32_t no_undertemperature_time;
uint32_t no_pduLoad_time;
uint32_t pduLoad_time;

uint32_t volt_tick, temp_tick, stat_tick, cfgr_tick,
		 volt_read_time, temp_read_time, stat_read_time,
		 ADC_volt_tick, ADC_temp_tick, ADC_stat_tick;

uint32_t volt_error, temp_error, stat_error;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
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

  HAL_Delay(2000);

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_FDCAN2_Init();
  MX_I2C2_Init();
  MX_I2C1_Init();
  MX_ADC3_Init();
  MX_ADC1_Init();
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */

  PDU_Measure_Init(&adc1, &adc3, &Current1, &Current2, &TDK1_TEMP, &TDK2_TEMP, &AmbientTEMP, &AmbientHUM, &VOUT_dvPC, &NTC6, &VREFint);

  /* Start Peripherals */

  ADC_Start();

  FDCAN_Start();

  HAL_TIM_Base_Start_IT(&htim14);

  /* Initialise PDU & BMS */

  BMS_Init(&master, slave_array, &hspi1, GPIOA, GPIOB, SPI1_CS_Pin, AMS_OK_Pin, &bms, 1, 0);

  ADC_Ready = 1;

  PDU_Init(&pdu, &pid1, &dac1, &hi2c1, &bms, &tdk, &dacInfo, &pcg, &pi);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  for (ID_t id = ID_0; id < SLAVES_NUM; ++id)
	  {
		  pecErrors[id] = slave_array[id].pec_errors;
	  }

	  pdu.DAC_1 = MCP4725_isConnected(&dac1);
	  pdu.DAC_2 = MCP4725_isConnected(&dac2);

	  Sensing101();

	  Enable_CFan(&bms, &pdu);

//	  GE_CONST_CHECK(&pdu, &bms, &pcg);

	  FDCAN_RESET();

	  if(ADC_Ready && (!reg_locked))
	  {
		  if (HAL_GetTick() - ADC_volt_tick > 100)
		  {
			  ADC_volt_tick = HAL_GetTick();
			  update_voltages(&master, slave_array, &bms, ID_0, MD_0);
			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
				  while (poll_status(&master, id) != OK)
					  HAL_Delay(5);
			  reg_locked = 1;
			  ADC_Ready  = 1;

			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
			  {
				  if(read_voltage_registers(&master, slave_array, &bms, id, 3) != OK)
					  volt_error++;
			  }
			  volt_read_time = HAL_GetTick() - volt_tick;
			  volt_tick = HAL_GetTick();
			  reg_locked = 0;
			  first_volt_measurement_taken = 1;
		  }

		  if (HAL_GetTick() - ADC_temp_tick > 350)
		  {
			  ADC_temp_tick = HAL_GetTick();
			  update_temperatures(&master, ID_0, MD_0);
			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
				  while (poll_status(&master, id) != OK)
					  HAL_Delay(5);
			  reg_locked = 1;
			  ADC_Ready = 1;

			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
			  {
				  if(read_temperature_registers(&master, slave_array, id, 3) != OK)
					  temp_error++;
			  }
			  temp_read_time = HAL_GetTick() - temp_tick;
			  temp_tick = HAL_GetTick();
			  reg_locked = 0;
			  first_temp_measurement_taken = 1;
		  }

		  if (HAL_GetTick() - ADC_stat_tick > 600)
		  {
			  ADC_stat_tick = HAL_GetTick();
			  update_status(&master, ID_0, MD_0);
			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
				  while (poll_status(&master, id) != OK)
					  HAL_Delay(5);
			  reg_locked = 1;
			  ADC_Ready = 1;

			  for(uint8_t id = ID_0; id < SLAVES_NUM; id++)
			  {
				  if(read_status_registers(&master, slave_array, id, 3) != OK)
					  stat_error++;
			  }
			  stat_read_time = HAL_GetTick() - stat_tick;
			  stat_tick = HAL_GetTick();
			  reg_locked = 0;
		  }

		  if (HAL_GetTick() - cfgr_tick > 2000)
		  {
			  cfgr_tick = HAL_GetTick();
			  for (ID_t id = ID_0; id < SLAVES_NUM; ++id)
				  read_cfgr_register(&master, slave_array, id, 3);

			  if (bms.state == SLAVE_ERROR)
			  {
				  uint8_t gpio[5] = {1,1,1,1,1};
				  uint8_t no_dcc[9] = {0,0,0,0,0,0,0,0,0};
				  safe_write_cfgr(&master, slave_array, 0, gpio, 1, 0, UV_THRESHOLD, OV_THRESHOLD, no_dcc, 0, 3);
			  }
		  }
	  }

	  if (first_volt_measurement_taken && first_temp_measurement_taken)
	  {
		  /* Update BMS ErrorCode */

		  update_BMS_Errors(&master, slave_array, &bms, &pdu);

		  /* If the errorCode detects a BMS Error, notify PDU_ErrorHandler() with the BMS ErrorCode value */

		  if (bms.state == BMS_OK)
		  {
			  HAL_GPIO_WritePin(master.AMS_OK, master.AMS_OKPin, GPIO_PIN_RESET);

			  pdu.ams_error = 0;
		  }
		  else
			  pdu_fault(&pdu, &tdk, &bms);
	  }

//	  if (pcg.precharge_enabled == PCG_Off)
//	  {
		  if(pdu.DAC_1)
		  {
			  Current_Control(&pdu, &bms, &pid1, &dac1, &pid2, &dac2, &tdk, &pcg, &pi);
		  }
		  else
		  {
			  pdu_fault(&pdu, &tdk, &bms);
		  }
//	  }
//	  else if (pcg.precharge_enabled == PCG_Done && bms.state == BMS_OK)
//	  {
//		  BIGLV_Init(&pdu, &pid2, &dac2, &hi2c2, &tdk, &dacInfo, &pcg);
//
//		  if (pdu.DAC_1 && pdu.DAC_2)
//		  {
//			  Current_Control(&pdu, &bms, &pid1, &dac1, &pid2, &dac2, &tdk, &pcg, &pi);
//		  }
//		  else
//		  {
//			  pdu_fault(&pdu, &tdk, &bms);
//		  }
//	  }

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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 68;
  RCC_OscInitStruct.PLL.PLLP = 1;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 6144;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_ADC|RCC_PERIPHCLK_FDCAN;
  PeriphClkInitStruct.PLL2.PLL2M = 1;
  PeriphClkInitStruct.PLL2.PLL2N = 30;
  PeriphClkInitStruct.PLL2.PLL2P = 2;
  PeriphClkInitStruct.PLL2.PLL2Q = 2;
  PeriphClkInitStruct.PLL2.PLL2R = 2;
  PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2VCIRANGE_3;
  PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2VCOWIDE;
  PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
  PeriphClkInitStruct.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL2;
  PeriphClkInitStruct.AdcClockSelection = RCC_ADCCLKSOURCE_PLL2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim14)
	{
		BMS_Error_Msg_CAN_Tx(&bms);

		PDU_Error_Msg_CAN_Tx(&pdu);

		Cell_Temp_CAN_Tx(&bms);

		Cell_Voltage_CAN_Tx(&bms);

		PDU_Status_CAN_Tx(&bms, &pdu, &tdk, &dacInfo, &pcg, &pi);

		FDCAN_Tx();
	}
}

//void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
//{
//	if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
//	{
//		if(HAL_FDCAN_GetRxMessage(&hfdcan2, FDCAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
//		{
//			Error_Handler();
//		}
//		if(RxHeader.Identifier == PCG_DONE)
//		{
//			pcg.precharge_enabled = RxData[0] & 0x01;
//
//			if (pcg.precharge_enabled == PCG_Off)
//			{
//				OPEN_UP = 0;
//			}
//		}
//	}
//}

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

#ifdef  USE_FULL_ASSERT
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
