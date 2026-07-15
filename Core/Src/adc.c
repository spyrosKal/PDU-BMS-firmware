/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.c
  * @brief   This file provides code for the configuration
  *          of the ADC instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "adc.h"

/* USER CODE BEGIN 0 */
#include "global_variables.h"

ADC_HandleTypeDef hadc1;

extern ADC_1Struct adc1;
extern ADC_3Struct adc3;

uint32_t time_sense, tick_sense;
uint32_t time_pdu, tick_pdu;

/* USER CODE END 0 */

ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc3;
DMA_HandleTypeDef hdma_adc1;
DMA_HandleTypeDef hdma_adc3;

/* ADC1 init function */
void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV16;
  hadc1.Init.Resolution = ADC_RESOLUTION_16B;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.NbrOfConversion = 7;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_CIRCULAR;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
  hadc1.Init.OversamplingMode = DISABLE;
  hadc1.Init.Oversampling.Ratio = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_810CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  sConfig.OffsetSignedSaturation = DISABLE;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_5;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_11;
  sConfig.Rank = ADC_REGULAR_RANK_3;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_17;
  sConfig.Rank = ADC_REGULAR_RANK_4;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = ADC_REGULAR_RANK_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = ADC_REGULAR_RANK_6;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_15;
  sConfig.Rank = ADC_REGULAR_RANK_7;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}
/* ADC3 init function */
void MX_ADC3_Init(void)
{

  /* USER CODE BEGIN ADC3_Init 0 */

  /* USER CODE END ADC3_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC3_Init 1 */

  /* USER CODE END ADC3_Init 1 */

  /** Common config
  */
  hadc3.Instance = ADC3;
  hadc3.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV16;
  hadc3.Init.Resolution = ADC_RESOLUTION_12B;
  hadc3.Init.DataAlign = ADC3_DATAALIGN_RIGHT;
  hadc3.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc3.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc3.Init.LowPowerAutoWait = DISABLE;
  hadc3.Init.ContinuousConvMode = ENABLE;
  hadc3.Init.NbrOfConversion = 1;
  hadc3.Init.DiscontinuousConvMode = DISABLE;
  hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc3.Init.DMAContinuousRequests = ENABLE;
  hadc3.Init.SamplingMode = ADC_SAMPLING_MODE_NORMAL;
  hadc3.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_CIRCULAR;
  hadc3.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc3.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
  hadc3.Init.OversamplingMode = DISABLE;
  hadc3.Init.Oversampling.Ratio = ADC3_OVERSAMPLING_RATIO_2;
  if (HAL_ADC_Init(&hadc3) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_VREFINT;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC3_SAMPLETIME_2CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  sConfig.OffsetSign = ADC3_OFFSET_SIGN_NEGATIVE;
  if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC3_Init 2 */

  /* USER CODE END ADC3_Init 2 */

}

void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspInit 0 */

  /* USER CODE END ADC1_MspInit 0 */
    /* ADC1 clock enable */
    __HAL_RCC_ADC12_CLK_ENABLE();

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**ADC1 GPIO Configuration
    PC1     ------> ADC1_INP11
    PA0     ------> ADC1_INP16
    PA1     ------> ADC1_INP17
    PA2     ------> ADC1_INP14
    PA3     ------> ADC1_INP15
    PC4     ------> ADC1_INP4
    PC5     ------> ADC1_INP8
    PB0     ------> ADC1_INP9
    PB1     ------> ADC1_INP5
    */
    GPIO_InitStruct.Pin = AmbientTEMP_Pin|NTC_TDK1_Pin|NTC_TDK2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = IMON_PC_Pin|HUMIDITY_Pin|VOUT_PC_Pin|NTC6_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = Current_Sense1_Pin|Current_Sense2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* ADC1 DMA Init */
    /* ADC1 Init */
    hdma_adc1.Instance = DMA1_Stream1;
    hdma_adc1.Init.Request = DMA_REQUEST_ADC1;
    hdma_adc1.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_adc1.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_adc1.Init.MemInc = DMA_MINC_ENABLE;
    hdma_adc1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma_adc1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_adc1.Init.Mode = DMA_CIRCULAR;
    hdma_adc1.Init.Priority = DMA_PRIORITY_LOW;
    hdma_adc1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_adc1) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(adcHandle,DMA_Handle,hdma_adc1);

  /* USER CODE BEGIN ADC1_MspInit 1 */

  /* USER CODE END ADC1_MspInit 1 */
  }
  else if(adcHandle->Instance==ADC3)
  {
  /* USER CODE BEGIN ADC3_MspInit 0 */

  /* USER CODE END ADC3_MspInit 0 */
    /* ADC3 clock enable */
    __HAL_RCC_ADC3_CLK_ENABLE();

    /* ADC3 DMA Init */
    /* ADC3 Init */
    hdma_adc3.Instance = DMA2_Stream0;
    hdma_adc3.Init.Request = DMA_REQUEST_ADC3;
    hdma_adc3.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_adc3.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_adc3.Init.MemInc = DMA_MINC_ENABLE;
    hdma_adc3.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma_adc3.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_adc3.Init.Mode = DMA_CIRCULAR;
    hdma_adc3.Init.Priority = DMA_PRIORITY_LOW;
    hdma_adc3.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_adc3) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(adcHandle,DMA_Handle,hdma_adc3);

  /* USER CODE BEGIN ADC3_MspInit 1 */

  /* USER CODE END ADC3_MspInit 1 */
  }
}

void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle)
{

  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspDeInit 0 */

  /* USER CODE END ADC1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_ADC12_CLK_DISABLE();

    /**ADC1 GPIO Configuration
    PC1     ------> ADC1_INP11
    PA0     ------> ADC1_INP16
    PA1     ------> ADC1_INP17
    PA2     ------> ADC1_INP14
    PA3     ------> ADC1_INP15
    PC4     ------> ADC1_INP4
    PC5     ------> ADC1_INP8
    PB0     ------> ADC1_INP9
    PB1     ------> ADC1_INP5
    */
    HAL_GPIO_DeInit(GPIOC, AmbientTEMP_Pin|NTC_TDK1_Pin|NTC_TDK2_Pin);

    HAL_GPIO_DeInit(GPIOA, IMON_PC_Pin|HUMIDITY_Pin|VOUT_PC_Pin|NTC6_Pin);

    HAL_GPIO_DeInit(GPIOB, Current_Sense1_Pin|Current_Sense2_Pin);

    /* ADC1 DMA DeInit */
    HAL_DMA_DeInit(adcHandle->DMA_Handle);
  /* USER CODE BEGIN ADC1_MspDeInit 1 */

  /* USER CODE END ADC1_MspDeInit 1 */
  }
  else if(adcHandle->Instance==ADC3)
  {
  /* USER CODE BEGIN ADC3_MspDeInit 0 */

  /* USER CODE END ADC3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_ADC3_CLK_DISABLE();

    /* ADC3 DMA DeInit */
    HAL_DMA_DeInit(adcHandle->DMA_Handle);
  /* USER CODE BEGIN ADC3_MspDeInit 1 */

  /* USER CODE END ADC3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* ADC Callback function */
//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc1)
//{
//	 Sensing101();
//}

void ADC_Start()
{
	  HAL_ADCEx_Calibration_Start(&hadc1, ADC_CALIB_OFFSET, ADC_SINGLE_ENDED);

	  HAL_ADCEx_Calibration_Start(&hadc1, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED);

	  HAL_ADCEx_Calibration_Start(&hadc3, ADC_CALIB_OFFSET, ADC_SINGLE_ENDED);

	  HAL_ADCEx_Calibration_Start(&hadc3, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED);

	  HAL_ADC_Start_DMA(&hadc1,(uint32_t *)adc1.adc_buf, ADC1_BUF_LEN);

	  HAL_ADC_Start_DMA(&hadc3,(uint32_t *)adc3.adc_buf, ADC3_BUF_LEN);
}

/*-------------------------------- MOVING AVERAGE FUNCTIONS --------------------------------*/

Moving_AVG Current1;
Moving_AVG Current2;
Moving_AVG TDK1_TEMP;
Moving_AVG TDK2_TEMP;
Moving_AVG AmbientTEMP;
Moving_AVG AmbientHUM;
Moving_AVG VOUT_dvPC;
Moving_AVG NTC6;
Moving_AVG VREFint;

ADC_1Struct adc1;
ADC_3Struct adc3;


void Sensing101()
{

		/* ADC Calculations */

		AmbientTEMP.data = (float)adc1.adc_buf[2];
		if(AmbientTEMP.data != 0) (float)moving_average_update(&AmbientTEMP);
		pdu.LV_temperature = (uint8_t)(-60.625 + 206.25 * AmbientTEMP.Value / ADC1_FS);

		AmbientHUM.data = (float)adc1.adc_buf[3];
		if(AmbientHUM.data != 0) (float)moving_average_update(&AmbientHUM);
		pdu.LV_humidity = (-12.5 + 125 * AmbientHUM.Value / ADC1_FS);


		VREFint.data = (float)adc3.adc_buf[0];
		if(VREFint.data != 0) pdu.Vref = 3.3 * VREF / moving_average_update(&VREFint);

		/* NTC used for the temp measurement of the TDKZ DC-DC: NXFS15XH103FEAB025 */

		// The value is multiplied by 3.0 to have the same reference voltage as the LTC6811 and use the same lookup tables

		TDK1_TEMP.data = adc1.adc_buf[4];
		if(TDK1_TEMP.data != 0) moving_average_update(&TDK1_TEMP);
		float dc_dc_voltage = 3.0 * TDK1_TEMP.Value / ADC1_FS;
		uint16_t position   = lookup_value(NTC_voltage, NTC_LUT_LENGTH, dc_dc_voltage);
		pdu.TDK1_temp = position / 2.0;

		TDK2_TEMP.data = adc1.adc_buf[5];
		if(TDK2_TEMP.data != 0) moving_average_update(&TDK2_TEMP);
		float dc_dc2_voltage = 3.0 * TDK2_TEMP.Value / ADC1_FS;
		uint16_t position2   = lookup_value(NTC_voltage, NTC_LUT_LENGTH, dc_dc2_voltage);
		pdu.TDK2_temp = position2 / 2.0;

		NTC6.data = adc1.adc_buf[6];
		if(NTC6.data != 0) moving_average_update(&NTC6);
		float CELL7_voltage = 3.0 * NTC6.Value / ADC1_FS;
		uint16_t position3   = lookup_value(NTC_voltage, NTC_LUT_LENGTH, CELL7_voltage);
		pdu.CELL7_temp = position3 / 2.0;

//		if (pdu.TDK1_temp > 120)
//		{
//			pdu.tdkLV_overtemp = 1;
//			pdu.state = TDK1_OVERTEMP;
//			xTaskNotify(PDU_Error_Handle, pdu->state, eSetValueWithOverwrite);
//		}
//		else
//			pdu.tdkLV_overtemp = 0;
//
//		if (pdu.TDK2_temp > 120)
//		{
//			pdu.tdkTS_overtemp = 1;
//			pdu.state = TDK1_OVERTEMP;
//			xTaskNotify(PDU_Error_Handle, pdu->state, eSetValueWithOverwrite);
//		}
//		else
//			pdu.tdkTS_overtemp = 0;

}

void PDU_Measure_Init(ADC_1Struct *adc1, ADC_3Struct *adc3, Moving_AVG *Current1, Moving_AVG *Current2, Moving_AVG *TDK1_TEMP, Moving_AVG *TDK2_TEMP,
		              Moving_AVG *AmbientTEMP, Moving_AVG *AmbientHUM, Moving_AVG *VOUT_dvPC, Moving_AVG *NTC6, Moving_AVG *VREFint)
{
	adc1->cnt = 0;
	adc3->cnt = 0;

	InitializeArray(adc1->adc_buf, ADC1_BUF_LEN, 0);
	InitializeArray(adc3->adc_buf, ADC3_BUF_LEN, 0);

	InitializeMovAverageStruct(Current1    , 	0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(Current2    , 	0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(TDK1_TEMP   ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(TDK2_TEMP   ,	0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(AmbientTEMP ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(AmbientHUM  ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(VOUT_dvPC   ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);
	InitializeMovAverageStruct(NTC6        ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 65535.0, 0.0);

	InitializeMovAverageStruct(VREFint     ,    0, 0, 0.0, 0.0, MOV_AVERAGE_BUF, 0, 0.0, 4096.0,  0.0);
}


void ADC_moving_average(Moving_AVG *mov_avg, float coefficient, float Vref)
{
	float mov = moving_average_update(mov_avg);
	mov_avg->Final_Value = Vref * mov / (coefficient * mov_avg->resolution);
}

float moving_average_update(Moving_AVG *mov_avg)
{
	if((mov_avg->first_loop_flag) == 0)
	{
		mov_avg->Mov_average_buffer[mov_avg->iterration_index] = mov_avg->data;
		mov_avg->sum += mov_avg->data;
		mov_avg->Value  = mov_avg->sum / (mov_avg->iterration_index + 1);
		mov_avg->iterration_index++;
		if(mov_avg->iterration_index == mov_avg->buffer_size)
		{
			mov_avg->first_loop_flag = 1;
			mov_avg->iterration_index = 0;
		}
		return mov_avg->Value;
	}

		mov_avg->sum -= mov_avg->Mov_average_buffer[mov_avg->iterration_index];
		mov_avg->Mov_average_buffer[mov_avg->iterration_index] = mov_avg->data;
		mov_avg->sum += mov_avg->data;
		mov_avg->Value  = mov_avg->sum / mov_avg->buffer_size;
		mov_avg->iterration_index++;
	    if(mov_avg->iterration_index >= mov_avg->buffer_size) mov_avg->iterration_index = 0;

	return mov_avg->Value;
}

void InitializeMovAverageStruct(Moving_AVG *mov_avg, uint8_t first_loop, float Final_Value, float Value, float sum, uint8_t buffer_size,
							    uint8_t iterration_index, float data, float resolution, float array_value)
{
	mov_avg->first_loop_flag    = first_loop;
	mov_avg->Final_Value        = Final_Value;
	mov_avg->Value              = Value;
	mov_avg->sum                = sum;
	mov_avg->buffer_size        = buffer_size;
	mov_avg->iterration_index   = iterration_index;
	mov_avg->data               = data;
	mov_avg->resolution         = resolution;

	fInitializeArray(mov_avg->Mov_average_buffer, buffer_size, array_value);
}

void InitializeArray(uint16_t *array, const int size, const int value)
{
	for(int i = 0; i<size; i++)
	{
		array[i] = value;
	}
}

void fInitializeArray(float *array, const int size, const int value)
{
	for(int i = 0; i<size; i++)
	{
		array[i] = value;
	}
}


/* USER CODE END 1 */
