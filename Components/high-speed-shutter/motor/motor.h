#ifndef HIGH_SPEED_SHUTTER_MOTOR_MOTOR_H_
#define HIGH_SPEED_SHUTTER_MOTOR_MOTOR_H_

#include <core/observer.h>
#include <core/machine.h>
#include <core/task.h>
#include "tim.h"
#include "adc.h"
#include <high-speed-shutter/motor/foc/foc-struct.h>
#include <high-speed-shutter/motor/pid/pid.h>
#include <high-speed-shutter/motor/generator/generator.h>
#include "common.h"

#define NUM_OF_FAULT_REGISTER	3
#define SCALE					4

M_OBS_SUBJECT_DEF(motor_nFault)
M_OBS_NODE_DEF(motor_drvResponse)

M_TASK_DEF(timeoutZeroPos)

typedef void (*Motor_Callback_t)(void);

extern Motor_Callback_t motorCallback;
typedef struct MotorFOC
{
	adc_val_t adcVal;
	phase_cur_t iPhase;
	alpha_beta_cur_t iAB;
	dq_cur_t iDQ;
	alpha_beta_vol_t vAB;
	dq_vol_t vDQ;
	theta_t theta;
	svpwm_output_t svmOut;
	pid_ctrl_t posCtrl;
	generator gen;
	int32_t S_;
	int32_t aRef, vRef, pRef;
	int32_t setPosition;
	int32_t position;
	int32_t d_term;
	int32_t P_term;
	int32_t D_term;
	int32_t I_term;
	int32_t preIterm;
	int32_t preErr;
	int32_t preAngle;
	int32_t setTorque;
	uint8_t downsampling;
	uint8_t commandStatus;
	uint8_t faultStatus[NUM_OF_FAULT_REGISTER];	// Detail Status of Fault in each Register
} motor_foc_t;
extern motor_foc_t motor;


typedef struct LogData
{
	int32_t angle;
	int32_t d_term;
	int32_t P_term;
	int32_t D_term;
	int32_t I_term;
	int32_t out;
}log_data_t;

typedef struct buffer {
	int32_t count;
	bool log_state;
	log_data_t dataBuffer[2000];
}log_data_buffer_t;

extern log_data_buffer_t log_buffer;
typedef struct AlgoCtrl
{
	int32_t kP;
	int32_t kD;
	int32_t kI;
	int32_t A, V;
	uint16_t powerMaxVal;
} Algo_ctrl_t;
extern Algo_ctrl_t algoCtrl;

MACHINE_DEF(motor)

STATE_DEF(MOTOR_STARTUP);
STATE_DEF(MOTOR_CONFIG_DRV);
STATE_DEF(MOTOR_CALIB_CURRENT);
STATE_DEF(MOTOR_CALIB_HALL);
STATE_DEF(MOTOR_READY);
STATE_DEF(MOTOR_RUNNING);
STATE_DEF(MOTOR_FAULT_CHECK);

void Motor_Update_Null(void);
void Motor_ExecuteFOC(void);
void Motor_Calib(void);

enum MOTOR_EVENT
{
	MOTOR_DRV_FAULT,
	MOTOR_DRV_RESPOND_OK,
	MOTOR_DRV_RESPOND_FAULT,
	MOTOR_DRV_CALIB,
	MOTOR_DRV_CALIB_CURRENT_DONE,
	MOTOR_DRV_CALIB_HALL_DONE,
	MOTOR_DRV_DISABLE,
	MOTOR_DRV_ENABLE,
	MOTOR_DRV_START,
	MOTOR_DRV_STOP,
};

static inline void Motor_Update_Position(int32_t p)
{
    motor.S_ = p;
    int32_t deltaSetP = motor.S_ - motor.setPosition;
    gStart(&motor.gen, algoCtrl.A, algoCtrl.V, deltaSetP << SCALE); //<<SCALE);
}

static inline void Motor_Update_Torque(int16_t val)
{
	motor.setTorque = val;
}

static inline void Motor_Register_Callback(Motor_Callback_t cb)
{
	LL_ADC_DisableIT_JEOS(ADC1);
	LL_ADC_DisableIT_JEOS(ADC2);
	LL_ADC_ClearFlag_JEOS(ADC1);
	LL_ADC_ClearFlag_JEOS(ADC2);
	motorCallback = cb;
	LL_ADC_EnableIT_JEOS(ADC1);
	LL_ADC_EnableIT_JEOS(ADC2);
}

static inline void Motor_Set_Duty(uint16_t a, uint16_t b, uint16_t c)
{
	LL_TIM_OC_SetCompareCH4(TIM1, a);
	LL_TIM_OC_SetCompareCH2(TIM1, b);
	LL_TIM_OC_SetCompareCH3(TIM1, c);
}

static inline void Motor_Enable(void)
{
	// RESET LOW pin DRVOFF
	LL_GPIO_ResetOutputPin(DRVOFF_GPIO_Port, DRVOFF_Pin);

	LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH4|
								  LL_TIM_CHANNEL_CH2|
								  LL_TIM_CHANNEL_CH3);
	Motor_Set_Duty(_TZ >> 1, _TZ >> 1, _TZ >> 1);
	LL_TIM_EnableCounter(TIM1);
}

static inline void Motor_Disable(void)
{
	// SET pin DRVOFF
	LL_GPIO_SetOutputPin(DRVOFF_GPIO_Port, DRVOFF_Pin);

	LL_TIM_DisableCounter(TIM1);

	LL_TIM_CC_DisableChannel(TIM1, LL_TIM_CHANNEL_CH4|
								   LL_TIM_CHANNEL_CH2|
								   LL_TIM_CHANNEL_CH3);
}

void Motor_Init(void);
void Motor_Init_Params(void);
void Motor_Reset(void);
#endif /* HIGH_SPEED_SHUTTER_MOTOR_MOTOR_H_ */
