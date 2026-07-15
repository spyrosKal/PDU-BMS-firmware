/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.h
  * @brief   This file contains all the function prototypes for
  *          the fdcan.c file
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
#ifndef __FDCAN_H__
#define __FDCAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

#include "global_variables.h"

/* USER CODE END Includes */

extern FDCAN_HandleTypeDef hfdcan2;

/* USER CODE BEGIN Private defines */

typedef enum
{
	/* Primary FDCAN */

	PRIMARY_GE  = 0x50,

	PRIMARY_PDU = 0x307,

	PCG_DONE    = 0x201,

}FDCAN_IDs_t;

typedef enum
{
	/* CAN Error*/
	CAN_OK			= 0,
	BUS_OFF			= 1,

} CAN_Error;

/* USER CODE END Private defines */

void MX_FDCAN2_Init(void);

/* USER CODE BEGIN Prototypes */

void FDCAN_RESET();

void FDCAN_Start();

void FDCAN_Tx();

void FDCAN_GE_Tx();

void PDU_Status_CAN_Tx(BMS_info *bms, PDUinfo *pdu, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi);

void Cell_Voltage_CAN_Tx(BMS_info* bmsInfo);

void Cell_Temp_CAN_Tx(BMS_info* bmsInfo);

void BMS_Error_Msg_CAN_Tx(BMS_info* bms);

void PDU_Error_Msg_CAN_Tx(PDUinfo *pdu);

void CAN_bus_off_check_reset(FDCAN_HandleTypeDef *hfdcan);

CAN_Error CAN_BusOFF_Reset();

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __FDCAN_H__ */

