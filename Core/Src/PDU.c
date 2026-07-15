#include "global_variables.h"

uint8_t PRECHARGE = 0;
uint8_t OPEN_UP = 0;
uint8_t CHECKING = 0;

float CARENT = 5;



PDUstatus_t PDU_Init(PDUinfo *pdu, PIDController *pid, MCP4725 *dac, I2C_HandleTypeDef *hi2c1, BMS_info *bms, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi)
{
	pdu_info_struct_init(pdu, tdk, dacInfo, pcg, pi);

#if CHARGING_ON
	return PDU_Charging;
#else
	DAC1_On(pdu, dac, hi2c1, dacInfo);

	TDK1_On(pdu, pid, dac, bms, tdk);

	pdu->state = PDU_OK;

	return CHECK;

#endif
}

void pdu_info_struct_init(PDUinfo *pdu, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg, PIinfo *pi)
{
	pdu->pdu_error = false;
	pdu->state = PDU_OK;
	pdu->ratio = 3.5;
	pdu->value_1 = 46;
	pdu->value_2 = 42;
	pdu->current_sense1 = 0;
	pdu->current_sense2 = 0;

	tdk->enable_tdk1 = TDK1_Off;
	tdk->enable_tdk2 = TDK2_Off;

	dacInfo->enable_dac1 = DAC1_Off;
	dacInfo->enable_dac2 = DAC2_Off;

	pcg->precharge_enabled = PCG_Off;

	pi->sharing_enabled = Off_PI;
}

void Current_Control(PDUinfo *pdu, BMS_info *bms, PIDController *pid1, MCP4725 *dac1, PIDController *pid2, MCP4725 *dac2, TDKinfo *tdk, PCGinfo *pcg, PIinfo *pi)
{
	Current1.data = (float)adc1.adc_buf[0];
	Current2.data = (float)adc1.adc_buf[1];

	if(Current1.data != 0) ADC_moving_average(&Current1, 1.0, pdu->Vref);
	if(Current2.data != 0) ADC_moving_average(&Current2, 1.0, pdu->Vref);

	pdu->current_sense1 = Current1.Final_Value / RGainL;
	pdu->current_sense2 = Current2.Final_Value / RGainR;

	Overcurrent_Check(pdu, tdk, bms);

//	Enable_DV(pdu);

	if (HAL_GetTick() > no_pduLoad_time && bms->state == BMS_OK)
	{
		no_pduLoad_time = HAL_GetTick() + NOLOAD;

		ENABLE_LV_TDK1();

		tdk->enable_tdk1 = TDK1_Enabled;
	}

	if (HAL_GetTick() > pduLoad_time  && pcg->precharge_enabled == PCG_Off)
	{
		pduLoad_time = HAL_GetTick() + LOAD;

		if(pdu->current_sense1 < 0.1)
		{
			DISABLE_LV_TDK1();

			tdk->enable_tdk1 = TDK1_Off;
		}

//		if(pdu->current_sense2 < 0.8)
//		{
//			pi->sharing_enabled = Off_PI;
//			pdu->ratio = 3.5;
//			pdu->value_1 = 46;
//			pdu->value_2 = 42;
//
//		    MCP4725_setValue(dac1, pdu->value_1, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);
//		    MCP4725_setValue(dac2, pdu->value_2, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);
//
//			DISABLE_VICOR_DAC2();
//			DISABLE_VICOR_TDK2();
//
//			tdk->enable_tdk2 = TDK2_Off;
//		}
	}

//	if(pdu->current_sense1 > 1.0 && pcg->precharge_enabled == PCG_Done)
//	{
//		pi->sharing_enabled = Enable_PI;
//
//		pdu->ratio = -3.5;
//
//		ENABLE_VICOR_DAC2();
//
//		ENABLE_VICOR_TDK2();
//	}

//	else if(pdu->current_sense2 < CARENT && pi->sharing_enabled == Enable_PI)
//	{
//		pdu->ratio += 0.005;
//	}

	if(pi->sharing_enabled == Enable_PI)
	{
		PIDController_Update(pid2, adc1.adc_buf[0], pdu->ratio * adc1.adc_buf[1]);
		pdu->value_2 = round(pid2->out);
	    MCP4725_setValue(dac2, pdu->value_2, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);

		PIDController_Update(pid1, adc1.adc_buf[0], pdu->ratio * adc1.adc_buf[1]);
		pdu->value_1 = round(pid1->out);
	    MCP4725_setValue(dac1, pdu->value_1, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);
	}
}

void BIGLV_Init(PDUinfo *pdu, PIDController *pid, MCP4725 *dac, I2C_HandleTypeDef *hi2c2, TDKinfo *tdk, DACinfo *dacInfo, PCGinfo *pcg)
{
	if ((pcg->precharge_enabled = PCG_Done) && (OPEN_UP == 0))
	{
		 DAC2_On(pdu, dac, hi2c2, dacInfo);

		 TDK2_On(pdu, pid, dac, tdk, pcg);

		 OPEN_UP = 1;
	}
}

PDUstatus_t TDK2_On(PDUinfo *pdu, PIDController *pid, MCP4725 *dac, TDKinfo *tdk, PCGinfo *pcg)
{
	if (pcg->precharge_enabled == PCG_Done)
	{
		tdk->enable_tdk2 = TDK2_Enabled;

		PIDController_Init(pid, Kp2, Ki2, Kds, tauS, outMin2, outMax2, intMin2, intMax2, Tt);

		ENABLE_VICOR_TDK2();

		return CHECK;
	}
	else tdk->enable_tdk2 = TDK2_Off;

	return PCG_NOT;
}

PDUstatus_t TDK1_On(PDUinfo *pdu, PIDController *pid, MCP4725 *dac, BMS_info *bms, TDKinfo *tdk)
{
	if (bms->mode == CHARGING)
	{
		 tdk->enable_tdk1 = TDK1_Off;

		 return PDU_Charging;
	}
	else tdk->enable_tdk1 = TDK1_Enabled;

	PIDController_Init(pid, Kp1, Ki1, Kds, tauS, outMin, outMax, intMin, intMax, Tt);

	ENABLE_LV_TDK1();

	return CHECK;
}

PDUstatus_t DAC2_On(PDUinfo *pdu, MCP4725 *dac, I2C_HandleTypeDef *hi2c2, DACinfo *dacInfo)
{
	ENABLE_VICOR_DAC2();

	*dac = MCP4725_init(hi2c2, MCP4725A3_ADDR_A00, Vcc);

	MCP4725_setValue(dac, pdu->value_2, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);

	pdu->DAC_2 = MCP4725_isConnected(dac);

	dacInfo->enable_dac2 = DAC2_Enabled;

	if (pdu->DAC_2 == false)
	{
		dacInfo->enable_dac2 = DAC2_Off;

		return DAC_COMM_ERROR;
	}
	return CHECK;
}

PDUstatus_t DAC1_On(PDUinfo *pdu, MCP4725 *dac, I2C_HandleTypeDef *hi2c1, DACinfo *dacInfo)
{
	ENABLE_LV_DAC1();

	*dac = MCP4725_init(hi2c1, MCP4725A3_ADDR_A00, Vcc);

	MCP4725_setValue(dac, pdu->value_1, MCP4725_EEPROM_MODE, MCP4725_POWER_DOWN_OFF);

	pdu->DAC_1 = MCP4725_isConnected(dac);

	dacInfo->enable_dac1 = DAC1_Enabled;

	if (pdu->DAC_1 == false)
	{
		dacInfo->enable_dac1 = DAC1_Off;

		return DAC_COMM_ERROR;
	}

	return CHECK;
}

void POR_DAC (PDUinfo *pdu, MCP4725 *dac1, MCP4725 *dac2, DACinfo *dacInfo)
{
	if (!pdu->DAC_1 && !pdu->DAC_2)
	{
		DISABLE_LV_DAC1();
		DISABLE_VICOR_DAC2();
		dacInfo->enable_dac1 = DAC1_Off;
		dacInfo->enable_dac2 = DAC2_Off;

		HAL_Delay(300);

		ENABLE_LV_DAC1();
		ENABLE_VICOR_DAC2();

		if (pdu->DAC_1 == MCP4725_isConnected(dac1) && pdu->DAC_2 == MCP4725_isConnected(dac2))
		{
			dacInfo->enable_dac1 = DAC1_Enabled;
			dacInfo->enable_dac2 = DAC2_Enabled;
		}
		else if (pdu->DAC_1 == MCP4725_isConnected(dac1) && !pdu->DAC_2 == MCP4725_isConnected(dac2))
		{
			dacInfo->enable_dac1 = DAC1_Enabled;
			dacInfo->enable_dac2 = DAC2_Off;
			pdu->last_error = DAC2_Error;
		}
		else if (!pdu->DAC_1 == MCP4725_isConnected(dac1) && pdu->DAC_2 == MCP4725_isConnected(dac2))
		{
			dacInfo->enable_dac1 = DAC1_Off;
			dacInfo->enable_dac2 = DAC2_Enabled;
			pdu->last_error = DAC1_Error;
		}
	}

	else if (!pdu->DAC_1 && pdu->DAC_2)
	{
		DISABLE_LV_DAC1();
		dacInfo->enable_dac1 = DAC1_Off;

		HAL_Delay(300);

		ENABLE_LV_DAC1();

		if (pdu->DAC_1 == MCP4725_isConnected(dac1))
		{
			dacInfo->enable_dac1 = DAC1_Enabled;
		}
		else
		{
			dacInfo->enable_dac1 = DAC1_Off;
			pdu->last_error = DAC1_Error;
		}
	}

	else if (pdu->DAC_1 && !pdu->DAC_2)
	{
		DISABLE_VICOR_DAC2();
		dacInfo->enable_dac2 = DAC2_Off;

		HAL_Delay(300);

		ENABLE_VICOR_DAC2();

		if (pdu->DAC_2 == MCP4725_isConnected(dac2))
		{
			dacInfo->enable_dac2 = DAC2_Enabled;
		}
		else
		{
			dacInfo->enable_dac2 = DAC2_Off;
			pdu->last_error = DAC2_Error;
		}
	}
}

void Enable_CFan(BMS_info *bms, PDUinfo *pdu)
{
	if ((bms->max_temp_cell.value > 40.0) && (pdu->current_sense1 > 1.0 || pdu->current_sense2 > 1.0) && (bms->mode == STDBY))
	{
		ENABLE_CFAN();
	}
	else if(bms->max_temp_cell.value < 38.0)
	{
		DISABLE_CFAN();
	}
}

void Enable_DV(PDUinfo *pdu)
{
	if(pdu->current_sense1 > 0.5 || pdu->current_sense2 > 0.5)
	{
		ENABLE_PC_DV();
	}
	else
		DISABLE_PC_DV();
}

void GE_CONST_CHECK(PDUinfo *pdu, BMS_info *bms, PCGinfo *pcg)
{
	if(pcg->precharge_enabled == PCG_Done && pdu->state == PDU_OK && bms->state == BMS_OK && pdu->DAC_1 && pdu->DAC_2 && !CHECKING)
	{
		pdu->GE_AVAILABLE = true;

		TxData2[0] = pdu->GE_AVAILABLE & 0x01;

		FDCAN_GE_Tx();

		CHECKING = true;
	}
	else if ((pcg->precharge_enabled != PCG_Done
			|| pdu->state != PDU_OK
			|| bms->state != BMS_OK
			|| !pdu->DAC_1
			|| !pdu->DAC_2
			|| pdu->current_sense1 > OVERCURRENT
			|| pdu->current_sense2 > OVERCURRENT)
			&& CHECKING)
	{
		pdu->GE_AVAILABLE = false;

		TxData2[0] = pdu->GE_AVAILABLE & 0x01;

		FDCAN_GE_Tx();

		CHECKING = false;
	}
}


/*-------------------------------- ERROR HANDLING FUNCTIONS --------------------------------*/

void Overcurrent_Check(PDUinfo *pdu, TDKinfo *tdk, BMS_info *bms)
{
	if(pdu->current_sense1 > MAX_OVERCURRENT)
	{
		pdu->state = Overcurrent_Error;

		DISABLE_LV_TDK1();
		tdk->enable_tdk1 = TDK1_Off;

		DISABLE_VICOR_TDK2();
		tdk->enable_tdk2 = TDK2_Off;

		pdu->tdkLV_overcurrent = 1;

		OCD_LED_ON();

		pdu_fault(pdu, tdk, bms);
	}

	if(pdu->current_sense2 > MAX_OVERCURRENT)
	{
		pdu->state = Overcurrent_Error;

		DISABLE_VICOR_TDK2();
		tdk->enable_tdk2 = TDK2_Off;

		DISABLE_LV_TDK1();
		tdk->enable_tdk1 = TDK1_Off;

		pdu->tdkTS_overcurrent = 1;

		OCD_LED_ON();

		pdu_fault(pdu, tdk, bms);
	}

	if (pdu->current_sense1 < OVERCURRENT || pdu->current_sense2 < OVERCURRENT)
		no_overcurrent_time = HAL_GetTick();

	if (HAL_GetTick() - no_overcurrent_time > OCD_TIMEOUT_MS)
	{
		pdu->state = Overcurrent_Error;

		DISABLE_LV_TDK1();
		tdk->enable_tdk1 = TDK1_Off;

		DISABLE_VICOR_TDK2();
		tdk->enable_tdk2 = TDK2_Off;

		if (pdu->current_sense1 > OVERCURRENT)
		{
			pdu->tdkLV_overcurrent = 1;
		}

		if (pdu->current_sense2 > OVERCURRENT)
		{
			pdu->tdkTS_overcurrent = 1;
		}

		OCD_LED_ON();

		pdu_fault(pdu, tdk, bms);
	}
}

void pdu_fault(PDUinfo *pdu, TDKinfo *tdk, BMS_info *bms)
{
	DISABLE_VICOR_TDK2();
	tdk->enable_tdk2 = TDK2_Off;

	DISABLE_LV_TDK1();
	tdk->enable_tdk1 = TDK1_Off;

    DISABLE_CHARGING();
    CLOSE_CHARGE_LED();
	bms->charge_flag = 0;

	pdu->pdu_error = true;

	Error_Handler();
}

/* Indicate AMS Error */

void ams_fault(MCU *master, PDUinfo *pdu)
{
	/* Along with PDU error open AMS_Fault and disable LV by opening both TDKZ */

	HAL_GPIO_WritePin(master->AMS_OK, master->AMS_OKPin, GPIO_PIN_SET);

	pdu->ams_error = true;
}

/* Check for AMS Errors if they can happen and update the respective error flags */

void update_BMS_Errors(MCU *master, LTC6811 *slave_array, BMS_info *bms, PDUinfo *pdu)
{
	/* BMS Info updating */
	update_BMS_info_struct(master, slave_array, bms);


//	if (pdu->CELL9_temp > bms->max_temp_cell.value)
//	{
//		bms->max_temp_cell.value = pdu->CELL9_temp;
//		bms->max_temp_cell.pos = 9;
//	}

	/* Check for what AMS Errors actually happen */
	if (bms->max_voltage_cell.value < OV_THRESHOLD)
		no_overvoltage_time = HAL_GetTick();

	if (bms->min_voltage_cell.value > UV_THRESHOLD)
		no_undervoltage_time = HAL_GetTick();

	if (bms->ov_flag_cell == 0)
		no_overvoltage_flag_time = HAL_GetTick();

	if (bms->uv_flag_cell == 0)
		no_undervoltage_flag_time = HAL_GetTick();

	if (bms->max_temp_cell.value < OT_THRESHOLD)
		no_overtemperature_time = HAL_GetTick();

	if (bms->min_temp_cell.value > UT_THRESHOLD)
		no_undertemperature_time = HAL_GetTick();

//	if (HAL_GetTick() - no_overvoltage_time > VOLTAGE_TIMEOUT_MS)
//		bms->state = OVERVOLTAGE;
//	else if (bms->state == OVERVOLTAGE)
//		bms->state = BMS_OK;

	if (HAL_GetTick() - no_undervoltage_time > VOLTAGE_TIMEOUT_MS)
	{
		bms->state = UNDERVOLTAGE;
		HAL_GPIO_WritePin(GPIOB, UndervoltageLED_Pin, SET);
	}
	else if (bms->state == UNDERVOLTAGE)
		bms->state = BMS_OK;

//	if (HAL_GetTick() - no_overvoltage_flag_time > VOLTAGE_TIMEOUT_MS)
//	{
//		bms->state = OVERVOLTAGE;
//		HAL_GPIO_WritePin(GPIOB, OvervoltageLED_Pin, SET);
//	}
//	else if (bms->state == OVERVOLTAGE)
//		bms->state = BMS_OK;

	if (HAL_GetTick() - no_undervoltage_flag_time > VOLTAGE_TIMEOUT_MS)
		bms->state = UNDERVOLTAGE;
	else if (bms->state == UNDERVOLTAGE)
		bms->state = BMS_OK;

	if (HAL_GetTick() - no_overtemperature_time > TEMP_TIMEOUT_MS)
		bms->state = OVERTEMP;
	else if (bms->state == OVERTEMP)
		bms->state = BMS_OK;

//	if (HAL_GetTick() - no_undertemperature_time > TEMP_TIMEOUT_MS)
//		bms->state = UNDERTEMP;
//	else if (bms->state == UNDERTEMP)
//		bms->state = BMS_OK;


	if (bms->slave_error != 0)
		bms->state = SLAVE_ERROR;
	else if (bms->state == SLAVE_ERROR)
		bms->state = BMS_OK;

	if (bms->comm_error != 0)
		bms->state = COMMUNICATION_ERROR;
	else if (bms->state == COMMUNICATION_ERROR)
		bms->state = BMS_OK;


	if (bms->state != BMS_OK)
		bms->last_error = bms->state;

}


/*-------------------------------- PID FUNCTIONS --------------------------------*/

void PIDController_Init(PIDController *pid, float Kp, float Ki, float Kd, float tau, float limMin, float limMax, float limMinInt, float limMaxInt, float Ts)
{

	pid->Kp = Kp;
	pid->Ki = Ki;
	pid->Kd = Kd;
	pid->tau = tau;
	pid->limMin = limMin;
	pid->limMax = limMax;
	pid->limMinInt = limMinInt;
	pid->limMaxInt = limMaxInt;
	pid->T = Ts;

	/* Clear controller variables */

	pid->integrator = 0.0f;
	pid->prevError  = 0.0f;

	pid->differentiator  = 0.0f;
	pid->prevMeasurement = 0.0f;

	pid->out = 0.0f;

}

float PIDController_Update(PIDController *pid, float setpoint, float measurement)
{
	/*
	* Error signal
	*/

    float error = setpoint - measurement;

	/*
	* Proportional
	*/

    float proportional = pid->Kp * error;

	/*
	* Integral term
	*/

    pid->integrator = pid->integrator + pid->Ki * (error + pid->prevError);

	/* Anti-wind-up via integrator clamping */

    if (pid->integrator > pid->limMaxInt) {

        pid->integrator = pid->limMaxInt;

    } else if (pid->integrator < pid->limMinInt) {

        pid->integrator = pid->limMinInt;
    }

	/*
	* Derivative (band-limited differentiator)
	*/

    pid->differentiator = -(2.0f * pid->Kd * (measurement - pid->prevMeasurement)	/* Note: derivative on measurement, therefore minus sign in front of equation! */
                          + (2.0f * pid->tau - pid->T) * pid->differentiator)
                          / (2.0f * pid->tau + pid->T);

	/*
	* Compute output and apply limits
	*/

    pid->out = proportional + pid->integrator + pid->differentiator;

    if (pid->out > pid->limMax) {

        pid->out = pid->limMax;

    } else if (pid->out < pid->limMin) {

        pid->out = pid->limMin;
    }

	/* Store error and measurement for later use */

    pid->prevError       = error;
    pid->prevMeasurement = measurement;

	/* Return controller output */

    return pid->out;
}

