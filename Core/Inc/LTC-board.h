#ifndef LTC_BOARD_H_
#define LTC_BOARD_H_

#include <stdint.h>
#include "main.h"

/* INCLUDES GENERAL BMS CONSTANTS USED IN THIS SPECIFIC APPLICATION */

/* General battery pack constants  */
#define SLAVES_NUM 		 1
#define CELLS_NUM 		 9
#define NTCS_NUM 		 5
#define RH_SENSORS_NUM   0       // Humidity Sensors in each PCB
#define RH_GPIO_NUM      0xFF   // Indicates in which slave GPIO (0 to 4) the humidity sensor is connected

#define MAX_ATTEMPTS     10

/*  The operating voltage of the batteries is 2.5V --> 4.2V  */
#define UV_THRESHOLD 	 2.670f
#define OV_THRESHOLD 	 4.200f
#define UT_THRESHOLD 	-10      /*under temperature threshold */
#define OT_THRESHOLD     60

/* Voltage constants used in the balancing process */
#define LOW_V   3.40
#define MID_V   3.90
#define HIGH_V  4.17

/* NTC voltage divider constants */
#define V_REF                   3.003f
#define NTC_CONST_RESISTOR_KOHM 10
#define NTC_LUT_LENGTH          201

/* ShutDown timing constants - Watchdogs */
#define COMM_TIMEOUT_MS    900  /* Time in ms after which the communication to a slave is considered lost and SDC must open */
#define VOLTAGE_TIMEOUT_MS 900  /* Time in ms after which a cell voltage is considered out of range and SDC must open */
#define TEMP_TIMEOUT_MS    900  /* Time in ms after which an NTC's temperature is considered out of range and SDC must open */

#define DIAGNOSE_ENABLED   0    /* 0: No diagnostic check will run during BMS_Init() */


extern const float    NTC_LUT[NTC_LUT_LENGTH];
extern float          NTC_voltage[NTC_LUT_LENGTH];
extern const uint8_t  ntc_to_cell_position[SLAVES_NUM][NTCS_NUM];

/* BMS Mode */
typedef enum
{
	STDBY 	  = 0,
	CHARGING     ,

}BMS_Mode_t;


#endif /* LTC_BOARD_H_ */

