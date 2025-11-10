#ifndef HIGH_SPEED_SHUTTER_MOTOR_PID_PID_H_
#define HIGH_SPEED_SHUTTER_MOTOR_PID_PID_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/**
  * @brief Handle of a PID component
  *
  * This structure holds all the parameters needed to implement
  * a proportional-integral-derivative controller function.
  * It also stores upper and lower limits used to saturate the
  * integral term and the output values of the controller.
  *
  */
typedef struct PID_Controller
{
	int32_t   wPrevProcessVarError;
	int32_t   wIntegralTerm;
	int32_t   wUpperIntegralLimit;
	int32_t   wLowerIntegralLimit;
	int16_t   hUpperOutputLimit;
	int16_t   hLowerOutputLimit;
	int16_t   hKpGain;
	int16_t   hKiGain;
	int16_t   hKdGain;
	uint16_t  hKpDivisor;
	uint16_t  hKiDivisor;
	uint16_t  hKdDivisor;
	uint16_t  hKpDivisorPOW2;
	uint16_t  hKiDivisorPOW2;
	uint16_t  hKdDivisorPOW2;
}pid_ctrl_t;

void PID_Init(pid_ctrl_t *pid);
void PID_Reset(pid_ctrl_t *pid);
void PID_Set_Gains(pid_ctrl_t *pid, int16_t kp, int16_t ki, int16_t kd, uint16_t kp_div_pow2, uint16_t ki_div_pow2, uint16_t kd_div_pow2);
void PID_Set_Limits(pid_ctrl_t *pid, int16_t out_max, int16_t out_min);
int16_t PID_Ctrl_Update(pid_ctrl_t* pid, int32_t wProcessVarError);
int16_t PI_Ctrl_Update(pid_ctrl_t* pid, int32_t wProcessVarError);

#endif /* HIGH_SPEED_SHUTTER_MOTOR_PID_PID_H_ */
