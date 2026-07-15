/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern ADC_HandleTypeDef hadc1;

extern ADC_HandleTypeDef hadc3;

/* USER CODE BEGIN Private defines */

#define ADC1_BUF_LEN        7
#define ADC3_BUF_LEN        1

#define adc_counter_const   1000

#define MOV_AVERAGE_BUF     11

#define TIME_MS()           uwTick
#define ADC_SAMPLE_TIME	    7   /*ms, adc sample time for various measurements*/



typedef struct
{
	volatile uint32_t cnt;

	uint16_t adc_buf[ADC1_BUF_LEN];

}ADC_1Struct;

typedef struct
{
	volatile uint32_t cnt;

	uint16_t adc_buf[ADC3_BUF_LEN];

}ADC_3Struct;

typedef struct Moving_AVG
{
	uint8_t first_loop_flag;
	float Final_Value;
	float Value;
	float sum;
	uint8_t buffer_size;
	float Mov_average_buffer[MOV_AVERAGE_BUF];
	uint8_t iterration_index;
	float data;
	float resolution;

}Moving_AVG;


/* USER CODE END Private defines */

void MX_ADC1_Init(void);
void MX_ADC3_Init(void);

/* USER CODE BEGIN Prototypes */

void Sensing101();

void ADC_Start();

void InitializeMovAverageStruct(Moving_AVG *mov_avg, uint8_t first_loop, float Final_Value, float Value, float sum, uint8_t buffer_size,
		                        uint8_t iterration_index, float data, float resolution, float array_value);

void InitializeArray(uint16_t *array, const int size, const int value);

void fInitializeArray(float *array, const int size, const int value);

float moving_average_update(Moving_AVG *mov_avg);

void ADC_moving_average(Moving_AVG *mov_avg, float coefficient, float Vref);

void PDU_Measure_Init(ADC_1Struct *adc1, ADC_3Struct *adc3, Moving_AVG *Current1, Moving_AVG *Current2, Moving_AVG *TDK1_TEMP, Moving_AVG *TDK2_TEMP,
		              Moving_AVG *AmbientTEMP, Moving_AVG *AmbientHUM, Moving_AVG *VOUT_dvPC, Moving_AVG *NTC6, Moving_AVG *VREFint);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

