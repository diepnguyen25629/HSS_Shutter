#include "motor.h"
#include "common.h"
#include <core/engine.h>
#include <console/log.h>
#include <high-speed-shutter/analog-hall/analog-hall.h>
#include <high-speed-shutter/drv8316/drv8316.h>
#include "adc.h"
#include "dma.h"
#include "cordic.h"

M_OBS_SUBJECT(motor_nFault)
M_OBS_NODE(motor_drvResponse)
MACHINE(motor)

Motor_Callback_t motorCallback = NULL;
motor_foc_t motor = { 0 };

void EXTI15_10_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler(nFAULT_Pin);
	if(motorMachine.currentState != Machine_NullState)
	{
		LL_TIM_DisableCounter(TIM1);
		LL_TIM_SetCounter(TIM1, 0);

		LL_TIM_CC_DisableChannel(TIM1,
		LL_TIM_CHANNEL_CH2 | LL_TIM_CHANNEL_CH3 | LL_TIM_CHANNEL_CH4);

		SM_POST(motorMachine, MOTOR_DRV_FAULT);
	}
}

static void Motor_PWM_Init_(void)
{
	// Initialize PWM MODULE
	MX_TIM1_Init();
	LL_TIM_CC_EnableChannel(TIM1,
			LL_TIM_CHANNEL_CH2 | LL_TIM_CHANNEL_CH3 | LL_TIM_CHANNEL_CH4);
	LL_TIM_EnableAllOutputs(TIM1);
	TIM1->CNT = _TZ;	// Must set = TIM.ARR value to skip 1 time of RCR (Repetition Counter).

	MX_CORDIC_Init();
    LL_CORDIC_Config(CORDIC,
    LL_CORDIC_FUNCTION_PHASE,
    LL_CORDIC_PRECISION_6CYCLES,
    LL_CORDIC_SCALE_0,
    LL_CORDIC_NBWRITE_1,
    LL_CORDIC_NBREAD_1,
    LL_CORDIC_INSIZE_16BITS,
    LL_CORDIC_OUTSIZE_16BITS);
}

static void Motor_Current_Measurement_Init_(void)
{
	MX_DMA_Init();

	MX_ADC1_Init();
	MX_ADC2_Init();
	MX_ADC3_Init();
	MX_ADC4_Init();
	MX_ADC5_Init();

	LL_ADC_StartCalibration(ADC1, LL_ADC_SINGLE_ENDED);
	LL_ADC_StartCalibration(ADC2, LL_ADC_SINGLE_ENDED);
	LL_ADC_StartCalibration(ADC3, LL_ADC_SINGLE_ENDED);
	LL_ADC_StartCalibration(ADC4, LL_ADC_SINGLE_ENDED);
	LL_ADC_StartCalibration(ADC5, LL_ADC_SINGLE_ENDED);

	while (LL_ADC_IsCalibrationOnGoing(ADC2) != 0
			&& LL_ADC_IsCalibrationOnGoing(ADC1) != 0
			&& LL_ADC_IsCalibrationOnGoing(ADC3) != 0
			&& LL_ADC_IsCalibrationOnGoing(ADC4) != 0
			&& LL_ADC_IsCalibrationOnGoing(ADC5) != 0) {
	}

	LL_ADC_EnableIT_JEOS(ADC1);
	LL_ADC_EnableIT_EOS(ADC3);
	LL_ADC_EnableIT_OVR(ADC1);
	LL_ADC_EnableIT_OVR(ADC2);
	LL_ADC_EnableIT_OVR(ADC3);

	//	LL_ADC_EnableIT_OVR(ADC3);
	//	LL_ADC_EnableIT_OVR(ADC4);
	//	LL_ADC_EnableIT_OVR(ADC5);

	LL_ADC_Enable(ADC1);
	LL_ADC_Enable(ADC2);
	LL_ADC_Enable(ADC3);
	LL_ADC_Enable(ADC4);
	LL_ADC_Enable(ADC5);


	LL_ADC_INJ_StartConversion(ADC1);
	LL_ADC_INJ_StartConversion(ADC2);
	LL_ADC_REG_StartConversion(ADC3);
	LL_ADC_REG_StartConversion(ADC4);
	LL_ADC_REG_StartConversion(ADC5);
}

void Motor_Init(void)
{
	SM_START(motorMachine, MOTOR_STARTUP);
}

void Motor_Init_Params(void)
{
	M_OBS_SUBJECT_INIT(motor_nFaultSubject, 0);

	Motor_PWM_Init_();
	Motor_Current_Measurement_Init_();
	AnalogHall_Init();

	PID_Set_Gains(&motor.posCtrl, 0, 0, 0, POS_KP_LOG, POS_KI_LOG, POS_KD_LOG);
	PID_Set_Limits(&motor.posCtrl, 32500, -32500);

	motorCallback = &Motor_Update_Null;
	motor.commandStatus = DRV_NONE;
}

void Motor_Reset(void)
{
	motor.setTorque = 0;
	motor.downsampling = 0;
}

M_OBS_NODE_HANDLER(motor_drvResponse)
{
	uint16_t *payload = (uint16_t*) data;

	uint8_t ic_status = ((*payload) >> 8U) & 0xFF;
	uint8_t data_ = (*payload) & 0xFF;

//	switch (motor.commandStatus) {
//	case DRV_READ_STT_1_REG:
//		LOG_PRINT("[MOTOR] STT 1 REG");
//		motor.faultStatus[0] = data_;
//		break;
//	case DRV_READ_STT_2_REG:
//		LOG_PRINT("[MOTOR] STT 2 REG");
//		motor.faultStatus[1] = data_;
//		break;
//	default:
//		break;
//	}

	if(ic_status == 0x00)
	{
		SM_EXECUTE(motorMachine, MOTOR_DRV_RESPOND_OK);
	}
	else
	{
		LOG_PRINTF("[MOTOR] Index: %d - Fault: %x-%x", motor.commandStatus, ic_status, data_);
		SM_EXECUTE(motorMachine, MOTOR_DRV_RESPOND_FAULT);
	}
}

void ADC1_2_IRQHandler(void)
{
	if (LL_ADC_IsActiveFlag_JEOS(ADC1) && LL_ADC_IsActiveFlag_JEOS(ADC2))
	{
		LL_ADC_ClearFlag_JEOS(ADC1);
		LL_ADC_ClearFlag_JEOS(ADC2);
		LL_GPIO_TogglePin(GPIOE, LL_GPIO_PIN_7);
//		LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_7);

		// Get ADC Value
		motor.adcVal.val_1 = (int16_t) LL_ADC_INJ_ReadConversionData12(ADC1,
		LL_ADC_INJ_RANK_1);	// iA
		motor.adcVal.val_2 = (int16_t) LL_ADC_INJ_ReadConversionData12(ADC2,
		LL_ADC_INJ_RANK_1);	// iB

		if (motorCallback != NULL) {
			motorCallback();
		}

//		LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_7);
	}
	else if (LL_ADC_IsActiveFlag_OVR(ADC1))	//OVR Flag
	{
		volatile uint16_t dummy = LL_ADC_REG_ReadConversionData12(ADC1);
		(void) dummy;
		LL_ADC_ClearFlag_OVR(ADC1);
		LOG_PRINT("[ADC] OVR1");
	}
	else if (LL_ADC_IsActiveFlag_OVR(ADC2))	//OVR Flag
	{
		volatile uint16_t dummy = LL_ADC_REG_ReadConversionData12(ADC1);
		(void) dummy;
		LL_ADC_ClearFlag_OVR(ADC2);
		LOG_PRINT("[ADC] OVR2");
	}
}
