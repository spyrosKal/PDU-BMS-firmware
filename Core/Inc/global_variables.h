#ifndef GLOBAL_VARIABLES_H_
#define GLOBAL_VARIABLES_H_

#include "main.h"

#include "stm32h7xx_ll_gpio.h"

#include <PDU.h>

#include "tim.h"

#include "fdcan.h"

#define ADC1_FS	 65535.0	/*ADC1 full scale-resolution*/


/* CAN Variables */
extern FDCAN_RxHeaderTypeDef RxHeader;
extern FDCAN_TxHeaderTypeDef TxHeader;
extern uint8_t RxData[64], TxData[64], TxData2[8];

/* Timer for FAN Control*/
extern TIM_HandleTypeDef htim3;

/* Timer for BMS Delays and Timing measurements */
extern TIM_HandleTypeDef htim1;

/* For Debugging */
extern uint32_t debug_mode;

extern ADC_1Struct adc1;
extern ADC_3Struct adc3;

extern Moving_AVG Current1;
extern Moving_AVG Current2;
extern Moving_AVG TDK1_TEMP;
extern Moving_AVG TDK2_TEMP;
extern Moving_AVG AmbientTEMP;
extern Moving_AVG AmbientHUM;
extern Moving_AVG VOUT_dvPC;
extern Moving_AVG NTC6;
extern Moving_AVG VREFint;

extern uint8_t OPEN_UP;
extern uint8_t CHECKING;



#endif /* GLOBAL_VARIABLES_H_ */
