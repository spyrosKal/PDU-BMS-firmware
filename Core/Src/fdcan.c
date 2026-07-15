/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.c
  * @brief   This file provides code for the configuration
  *          of the FDCAN instances.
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
#include "fdcan.h"

/* USER CODE BEGIN 0 */

FDCAN_ErrorCountersTypeDef can_error;
FDCAN_ProtocolStatusTypeDef can_status;
FDCAN_FilterTypeDef sFilterConfig;

FDCAN_RxHeaderTypeDef RxHeader;
FDCAN_TxHeaderTypeDef TxHeader;
uint8_t RxData[64], TxData[64], TxData2[8];

uint32_t can2_cnt;

uint32_t 	 canTx_errors;
uint32_t 	 can_error_time;

/* USER CODE END 0 */

FDCAN_HandleTypeDef hfdcan2;

/* FDCAN2 init function */
void MX_FDCAN2_Init(void)
{

  /* USER CODE BEGIN FDCAN2_Init 0 */

  /* USER CODE END FDCAN2_Init 0 */

  /* USER CODE BEGIN FDCAN2_Init 1 */

  /* USER CODE END FDCAN2_Init 1 */
  hfdcan2.Instance = FDCAN2;
  hfdcan2.Init.FrameFormat = FDCAN_FRAME_FD_BRS;
  hfdcan2.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan2.Init.AutoRetransmission = ENABLE;
  hfdcan2.Init.TransmitPause = DISABLE;
  hfdcan2.Init.ProtocolException = ENABLE;
  hfdcan2.Init.NominalPrescaler = 1;
  hfdcan2.Init.NominalSyncJumpWidth = 2;
  hfdcan2.Init.NominalTimeSeg1 = 117;
  hfdcan2.Init.NominalTimeSeg2 = 2;
  hfdcan2.Init.DataPrescaler = 1;
  hfdcan2.Init.DataSyncJumpWidth = 14;
  hfdcan2.Init.DataTimeSeg1 = 15;
  hfdcan2.Init.DataTimeSeg2 = 14;
  hfdcan2.Init.MessageRAMOffset = 0;
  hfdcan2.Init.StdFiltersNbr = 1;
  hfdcan2.Init.ExtFiltersNbr = 0;
  hfdcan2.Init.RxFifo0ElmtsNbr = 1;
  hfdcan2.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_64;
  hfdcan2.Init.RxFifo1ElmtsNbr = 0;
  hfdcan2.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_64;
  hfdcan2.Init.RxBuffersNbr = 0;
  hfdcan2.Init.RxBufferSize = FDCAN_DATA_BYTES_64;
  hfdcan2.Init.TxEventsNbr = 0;
  hfdcan2.Init.TxBuffersNbr = 0;
  hfdcan2.Init.TxFifoQueueElmtsNbr = 1;
  hfdcan2.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  hfdcan2.Init.TxElmtSize = FDCAN_DATA_BYTES_64;
  if (HAL_FDCAN_Init(&hfdcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN2_Init 2 */

  HAL_FDCAN_ConfigGlobalFilter(&hfdcan2, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);

   sFilterConfig.IdType = FDCAN_STANDARD_ID;
   sFilterConfig.FilterIndex = 0;
   sFilterConfig.FilterType = FDCAN_FILTER_MASK;
   sFilterConfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
   sFilterConfig.FilterID1 = 0x00; //Filter
   sFilterConfig.FilterID2 = 0x00; //Mask
   sFilterConfig.RxBufferIndex = 0;

   if (HAL_FDCAN_ConfigFilter(&hfdcan2, &sFilterConfig) != HAL_OK)
   {
    /* Filter configuration Error */
 	  Error_Handler();
   }

   TxHeader.IdType = FDCAN_STANDARD_ID;
   TxHeader.TxFrameType = FDCAN_DATA_FRAME;
   TxHeader.DataLength = FDCAN_DLC_BYTES_64;
   TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
   TxHeader.BitRateSwitch = FDCAN_BRS_ON;
   TxHeader.FDFormat = FDCAN_FD_CAN;
   TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
   TxHeader.MessageMarker = 0;

  /* USER CODE END FDCAN2_Init 2 */

}

void HAL_FDCAN_MspInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspInit 0 */

  /* USER CODE END FDCAN2_MspInit 0 */
    /* FDCAN2 clock enable */
    __HAL_RCC_FDCAN_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**FDCAN2 GPIO Configuration
    PB12     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* FDCAN2 interrupt Init */
    HAL_NVIC_SetPriority(FDCAN2_IT0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(FDCAN2_IT0_IRQn);
  /* USER CODE BEGIN FDCAN2_MspInit 1 */

  /* USER CODE END FDCAN2_MspInit 1 */
  }
}

void HAL_FDCAN_MspDeInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  if(fdcanHandle->Instance==FDCAN2)
  {
  /* USER CODE BEGIN FDCAN2_MspDeInit 0 */

  /* USER CODE END FDCAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_FDCAN_CLK_DISABLE();

    /**FDCAN2 GPIO Configuration
    PB12     ------> FDCAN2_RX
    PB13     ------> FDCAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_12|GPIO_PIN_13);

    /* FDCAN2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(FDCAN2_IT0_IRQn);
  /* USER CODE BEGIN FDCAN2_MspDeInit 1 */

  /* USER CODE END FDCAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

void BMS_Error_Msg_CAN_Tx(BMS_info* bms)
{
	uint8_t position_of_error = 0;

	if (bms->state == BMS_OK)
		position_of_error = 0xFF;

	else if (bms->state == UNDERVOLTAGE)
		position_of_error = bms->min_voltage_cell.pos;

	else if (bms->state == OVERVOLTAGE)
		position_of_error = bms->max_voltage_cell.pos;

	else if (bms->state == OVERTEMP)
		position_of_error = bms->max_temp_cell.pos;

	else if (bms->state == UNDERTEMP)
		position_of_error = bms->min_temp_cell.pos;

	else if (bms->state == COMMUNICATION_ERROR)
		position_of_error = bms->comm_error;

	else if (bms->state == SLAVE_ERROR)
		position_of_error = bms->slave_error;

	TxData[0] = (uint8_t)(bms->state);
	TxData[1] = (uint8_t)(bms->last_error);
	TxData[2] =  position_of_error;
}

void PDU_Error_Msg_CAN_Tx(PDUinfo *pdu)
{
	uint8_t error_pos = 0;

	if (pdu->state == PDU_OK)
		error_pos = 0xFF;

	else if (pdu->state == TDK1_OVERTEMP)
		error_pos = pdu->TDK1_temp;

	else if (pdu->state == TDK2_OVERTEMP)
		error_pos = pdu->TDK2_temp;

	TxData[3] = (uint8_t)(pdu->state);
	TxData[4] = (uint8_t)(pdu->last_error);
	TxData[5] =  error_pos;
}

void Cell_Temp_CAN_Tx(BMS_info* bmsInfo)
{
	TxData[6]  = (uint8_t)(bmsInfo->max_temp_cell.value  * 2); // Maximum temperature that can be measured is 90 deg C
	TxData[7]  = (uint8_t)(bmsInfo->max_temp_cell.pos);
	TxData[8]  = (uint8_t)(bmsInfo->min_temp_cell.value  * 2); // Minimum temperature that can be measured is 0  deg C
	TxData[9]  = (uint8_t)(bmsInfo->min_temp_cell.pos);
	TxData[10] = (uint8_t)(bmsInfo->avg_cell_temp        * 2);
}

void Cell_Voltage_CAN_Tx(BMS_info* bmsInfo)
{
	uint16_t max_cell_voltage = (uint16_t)(bmsInfo->max_voltage_cell.value * 10000);
	uint16_t min_cell_voltage = (uint16_t)(bmsInfo->min_voltage_cell.value * 10000);

	TxData[11] = max_cell_voltage >> 8;
	TxData[12] = max_cell_voltage;
	TxData[13] = bmsInfo->max_voltage_cell.pos;
	TxData[14] = min_cell_voltage >> 8;
	TxData[15] = min_cell_voltage;
	TxData[16] = bmsInfo->min_voltage_cell.pos;
	TxData[17] = bmsInfo->min_SoC;
	TxData[18] = bmsInfo->max_SoC;
}

void PDU_Status_CAN_Tx(BMS_info *bms, PDUinfo *pdu, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi)
{
	TxData[19] = ((pdu->ams_error         & 0x01) << 7) |
			     ((pdu->tdkLV_overtemp    & 0x01) << 6) |
			     ((pdu->tdkTS_overtemp    & 0x01) << 5) |
			     ((pdu->DAC_1             & 0x01) << 4) |
			     ((pdu->DAC_2             & 0x01) << 3) |
			     ((pdu->tdkLV_overcurrent & 0x01) << 2) |
			     ((pdu->tdkTS_overcurrent & 0x01) << 1) |
			     ((pdu->pdu_error         & 0x01) << 0) ;


	TxData[20] = ((tdk->enable_tdk1       & 0x11) << 6) |
			     ((tdk->enable_tdk2       & 0x11) << 4) |
			     ((pcg->precharge_enabled & 0x01) << 3) |
			     ((pi->sharing_enabled    & 0x01) << 2) |
				 ((pdu->GE_AVAILABLE      & 0x01) << 1) ;

	TxData[21] = (uint8_t) (pdu->TDK1_temp * 2);
	TxData[22] = (uint8_t) (pdu->TDK2_temp * 2);
	TxData[23] = (uint8_t) (pdu->LV_humidity);
	TxData[24] = (uint8_t) (pdu->LV_temperature);
	TxData[25] = (int32_t) (pdu->current_sense1*100.0f) >> 8;
	TxData[26] = (int32_t) (pdu->current_sense1*100.0f);
	TxData[27] = (int32_t) (pdu->current_sense2*100.0f) >> 8;
	TxData[28] = (int32_t) (pdu->current_sense2*100.0f);
	TxData[29] = (uint16_t)(pdu->ratio*100.0f) >> 8;
	TxData[30] = (uint16_t)(pdu->ratio*100.0f);

}


void FDCAN_Tx()
{
	TxHeader.Identifier = PRIMARY_PDU;
	TxHeader.DataLength = FDCAN_DLC_BYTES_64;

	if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
	{
		HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &TxHeader, TxData);
	}
	else
	{
		uint32_t txFifoRequest = HAL_FDCAN_GetLatestTxFifoQRequestBuffer(&hfdcan2);
		if (HAL_FDCAN_IsTxBufferMessagePending(&hfdcan2, txFifoRequest))
		{
			HAL_FDCAN_AbortTxRequest(&hfdcan2, txFifoRequest);
		}
	}
}

void FDCAN_GE_Tx()
{
	TxHeader.Identifier = PRIMARY_GE;
	TxHeader.DataLength = FDCAN_DLC_BYTES_8;

	if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) > 0)
	{
		HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan2, &TxHeader, TxData2);
	}
	else
	{
		uint32_t txFifoRequest = HAL_FDCAN_GetLatestTxFifoQRequestBuffer(&hfdcan2);
		if (HAL_FDCAN_IsTxBufferMessagePending(&hfdcan2, txFifoRequest))
		{
			HAL_FDCAN_AbortTxRequest(&hfdcan2, txFifoRequest);
		}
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

void FDCAN_Start()
{
	/* FDCAN 2 */
	  if(HAL_FDCAN_Start(&hfdcan2)!= HAL_OK)
	  {
	      Error_Handler();
	  }

	 if (HAL_FDCAN_ActivateNotification(&hfdcan2, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
	 {
	  /* Notification Error */
	     Error_Handler();
	 }

//	 HAL_FDCAN_ActivateNotification(&hfdcan2, FDCAN_IT_BUS_OFF, 0);
}

void FDCAN_RESET()
{
	  HAL_FDCAN_GetErrorCounters(&hfdcan2,&can_error);

	  HAL_FDCAN_GetProtocolStatus(&hfdcan2,&can_status);

	  FDCAN2->ECR  &= ~FDCAN_ECR_REC_Msk;
	  FDCAN2->ECR  &= ~FDCAN_ECR_TEC_Msk;

	  if(can_status.BusOff == 1)
	  {
		  can2_cnt++;

		  FDCAN2->CCCR &= ~FDCAN_CCCR_INIT_Msk; // Clear INIT bit to 0 to exit Initialization mode
	  }
}

void HAL_FDCAN_ErrorStatusCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t ErrorStatusITs)
{
	if (hfdcan == &hfdcan2)
	{
		if ((ErrorStatusITs & FDCAN_IT_BUS_OFF) != RESET)
		{
			CAN_bus_off_check_reset(hfdcan);
		}
	}
}

void CAN_bus_off_check_reset(FDCAN_HandleTypeDef *hfdcan)
{
	FDCAN_ProtocolStatusTypeDef protocolStatus = {};
	HAL_FDCAN_GetProtocolStatus(hfdcan, &protocolStatus);
	if (protocolStatus.BusOff)
	{
		CLEAR_BIT(hfdcan->Instance->CCCR, FDCAN_CCCR_INIT);
	}
}


/* USER CODE END 1 */
