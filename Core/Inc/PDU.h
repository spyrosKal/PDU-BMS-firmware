#ifndef PDU_H_
#define PDU_H_


#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"
#include <stdint.h>
#include "math.h"

#include <LTC.h>
#include <MCP4725.h>
#include "main.h"

#include "stm32h7xx_ll_gpio.h"

#include "global_variables.h"

/* Peripheral Includes */

#include "spi.h"
#include "i2c.h"
#include "adc.h"

//#include "tim.h"

#define	INITIALIZE_CHARGING() LL_GPIO_SetOutputPin(GPIOC, GPIO_PIN_3)
#define	OPEN_CHARGE_LED()     LL_GPIO_SetOutputPin(GPIOE, GPIO_PIN_3)

#define DISABLE_CHARGING()    LL_GPIO_ResetOutputPin(GPIOC, GPIO_PIN_3)
#define	CLOSE_CHARGE_LED()    LL_GPIO_ResetOutputPin(GPIOE, GPIO_PIN_3)

#define	ENABLE_LV_TDK1()      LL_GPIO_SetOutputPin(GPIOC, GPIO_PIN_7)
#define	DISABLE_LV_TDK1()     LL_GPIO_ResetOutputPin(GPIOC, GPIO_PIN_7)

#define	ENABLE_VICOR_TDK2()   LL_GPIO_SetOutputPin(GPIOC, GPIO_PIN_6)
#define	DISABLE_VICOR_TDK2()  LL_GPIO_ResetOutputPin(GPIOC, GPIO_PIN_6)

#define	ENABLE_LV_DAC1()      LL_GPIO_SetOutputPin(GPIOD, GPIO_PIN_1)
#define	DISABLE_LV_DAC1()     LL_GPIO_ResetOutputPin(GPIOD, GPIO_PIN_1)

#define	ENABLE_VICOR_DAC2()   LL_GPIO_SetOutputPin(GPIOD, GPIO_PIN_0)
#define DISABLE_VICOR_DAC2()  LL_GPIO_ResetOutputPin(GPIOD, GPIO_PIN_0)

#define	ENABLE_PC_DV()        LL_GPIO_SetOutputPin(GPIOD, GPIO_PIN_9)
#define DISABLE_PC_DV()       LL_GPIO_ResetOutputPin(GPIOD, GPIO_PIN_9)

#define	ENABLE_CFAN()        LL_GPIO_SetOutputPin(GPIOD, GPIO_PIN_13)
#define DISABLE_CFAN()       LL_GPIO_ResetOutputPin(GPIOD, GPIO_PIN_13)

#define	OCD_LED_ON()         LL_GPIO_SetOutputPin(GPIOE, GPIO_PIN_4)


#define Kp1                  0.0001
#define Kp2                 -0.0001
#define Ki1                  0.00005
#define Ki2                 -0.00005
#define Kds                  0
#define tauS                 0
#define Tt                   0.001

#define outMin               40
#define outMax               50
#define intMin               40
#define intMax               50
#define outMin2              36
#define outMax2              46
#define intMin2              36
#define intMax2              46

#define Vcc                  3.35
#define VREF                 0x05EF  // Address for VREF

#define RGain1               0.068
#define RGain2               0.30

#define RGainL               0.117
#define RGainR               0.119

#define NOLOAD               650
#define LOAD                 150

#define OCD_TIMEOUT_MS       700

#define MAX_OVERCURRENT       33

#define OVERCURRENT           26

#define CHARGING_ON           0

#define BMS_TEST              0


extern uint32_t no_overvoltage_time;
extern uint32_t no_undervoltage_time;
extern uint32_t no_overvoltage_flag_time;
extern uint32_t no_undervoltage_flag_time;
extern uint32_t no_overcurrent_time;
extern uint32_t no_overtemperature_time;
extern uint32_t no_undertemperature_time;
extern uint32_t no_pduLoad_time;
extern uint32_t pduLoad_time;


/************************* PDU Variables *************************/

typedef struct PDUinfo
{
	bool DAC_1;
	bool DAC_2;

	float current_sense1;
	float current_sense2;

    float ratio;

    float Vref;

	int16_t value_1;
	int16_t	value_2;

	/* FLAGS */
	uint8_t pdu_error         : 1;
	uint8_t ams_error         : 1;
	uint8_t tdkLV_overtemp    : 1;
	uint8_t tdkTS_overtemp    : 1;
	uint8_t tdkLV_overcurrent : 1;
	uint8_t tdkTS_overcurrent : 1;

	uint8_t GE_AVAILABLE      : 1;


	float TDK1_temp;
	float TDK2_temp;

	float CELL7_temp;

	float LV_humidity;
	float LV_temperature;

	enum
	{
		PDU_OK = 0        ,
		DAC1_Error        , /* I2C Communication lost with MCP4725 DAC1 (LV) */
		DAC2_Error        , /* I2C Communication lost with MCP4725 DAC2 (VICOR) */
		TDK1_Error        ,
		TDK2_Error        ,
		TDK1_OVERTEMP     , /* Pops in case of dcdc overload so we get overtemp */
		TDK2_OVERTEMP     , /* Pops in case of dcdc overload so we get overtemp */
		AMS_Error         , /* Error from the LTC6811 BMS Chip */
		Overcurrent_Error ,
		PRECHARGE_TEPO    ,
		ALL_DACZ_DEAD     ,
		ALL_TDKZ_DEAD     ,
		PDU_DISABLED      ,

	}state, last_error;

}PDUinfo;

typedef enum
{
	CHECK = 0      ,  /* Command executed without errors */
	PDU_Charging   ,  /* Returned when LV Battery is charging */
	DAC_COMM_ERROR ,  /* Returned when DAC slave has lost communication with the master */
	CRITICAL_ERROR ,
	PCG_NOT        ,  /* Returned when Precharge of TDK input capacitors did not happen */
	PDU_ENABLED    ,

}PDUstatus_t;

typedef enum
{
	TDK1_Off = 0 ,
	TDK2_Off     ,
	TDK1_Enabled ,
	TDK2_Enabled ,

}TDK_State_t;

typedef struct
{
	TDK_State_t enable_tdk1;
	TDK_State_t enable_tdk2;

}TDKinfo;

typedef enum
{
	DAC1_Off = 0 ,
	DAC1_Enabled ,
	DAC2_Off     ,
	DAC2_Enabled ,

}DAC_State_t;

typedef struct
{
	DAC_State_t enable_dac1;
	DAC_State_t enable_dac2;

}DACinfo;

typedef enum
{
	PCG_Off = 0 ,
	PCG_Done    ,

}PCG_State_t;

typedef struct
{
	PCG_State_t precharge_enabled;

}PCGinfo;

typedef enum
{
	Off_PI = 0 , /* State where TDK1(LV) is the only one supplying the LV system */
	Enable_PI  , /* State where both TDK1(LV) and TDK2(VIcor) is supplying the LV system */

}PI_State_t;

typedef struct
{
	PI_State_t sharing_enabled;

}PIinfo;


typedef enum
{
	DACuno	            = 1<<0 ,
	DACdue              = 1<<1 ,

}PDU_EventBits_t;


/* PI Controller Variables */

typedef struct PIDController
{

	/* Controller gains */
	float Kp;
	float Ki;
	float Kd;

	/* Derivative low-pass filter time constant */
	float tau;

	/* Output limits */
	float limMin;
	float limMax;

	/* Integrator limits */
	float limMinInt;
	float limMaxInt;

	/* Sample time (in seconds) */
	float T;

	/* Controller "memory" */
	float integrator;
	float prevError;			/* Required for integrator */
	float differentiator;
	float prevMeasurement;		/* Required for differentiator */

	/* Controller output */
	float out;

}PIDController;


extern PDUinfo            pdu;

extern BMS_info bms;
extern LTC6811  slave_array[16];
extern MCU 	    master;

extern PIDController pid1;
extern PIDController pid2;

extern MCP4725  dac1;
extern MCP4725  dac2;

extern TDKinfo tdk;
extern DACinfo dacInfo;
extern PCGinfo pcg;
extern PIinfo  pi;

void Enable_CFan          (BMS_info *bms, PDUinfo *pdu);
void Enable_DV            (PDUinfo *pdu);
void Overcurrent_Check    (PDUinfo *pdu, TDKinfo *tdk, BMS_info *bms);
void GE_CONST_CHECK       (PDUinfo *pdu, BMS_info *bms, PCGinfo *pcg);
void ams_fault            (MCU *master, PDUinfo *pdu);
void pdu_fault            (PDUinfo *pdu, TDKinfo *tdk, BMS_info *bms);
void Charge               (BMS_info *bmsInfo, MCU *master, LTC6811 *slave_array);
void Current_Control      (PDUinfo *pdu, BMS_info *bms, PIDController *pid1, MCP4725 *dac1, PIDController *pid2, MCP4725 *dac2, TDKinfo *tdk, PCGinfo *pcg, PIinfo *pi);
void BIGLV_Init           (PDUinfo *pdu, PIDController *pid, MCP4725 *dac, I2C_HandleTypeDef *hi2c2, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg);
void POR_DAC              (PDUinfo *pdu, MCP4725 *dac1, MCP4725 *dac2, DACinfo *dacInfo);
void update_BMS_Errors    (MCU *master, LTC6811 *slave_array, BMS_info *bmsInfo, PDUinfo *pdu);
void pdu_info_struct_init (PDUinfo *pdu, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi);

PDUstatus_t PDU_Init  (PDUinfo *pdu, PIDController *pid, MCP4725 *dac, I2C_HandleTypeDef *hi2c1, BMS_info *bms, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi);
PDUstatus_t Precharge (PDUinfo *pdu, PCGinfo *pcg);
PDUstatus_t DAC1_On   (PDUinfo *pdu, MCP4725 *dac, I2C_HandleTypeDef *hi2c1, DACinfo *dacInfo);
PDUstatus_t DAC2_On   (PDUinfo *pdu, MCP4725 *dac, I2C_HandleTypeDef *hi2c2, DACinfo *dacInfo);
PDUstatus_t TDK1_On   (PDUinfo *pdu, PIDController *pid, MCP4725 *dac, BMS_info *bms, TDKinfo *tdk);
PDUstatus_t TDK2_On   (PDUinfo *pdu, PIDController *pid, MCP4725 *dac, TDKinfo *tdk, PCGinfo *pcg);

void  PIDController_Init   (PIDController *pid, float Kp, float Ki, float Kd, float tau, float limMin, float limMax, float limMinInt, float limMaxInt, float Ts);
float PIDController_Update (PIDController *pid, float setpoint, float measurement);


#endif /* PDU_H_ */
