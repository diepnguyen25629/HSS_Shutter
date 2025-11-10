#ifndef HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_H_
#define HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_H_

#include <high-speed-shutter/motor/common.h>
#include <high-speed-shutter/motor/motor.h>
#include "foc-struct.h"

static inline int16_t clamp_int16(int32_t x)
{
    if (x > INT16_MAX) return INT16_MAX;
    if (x < INT16_MIN) return INT16_MIN;
    return (int16_t)x;
}

// ================== Sin/Cos Calculation ==================
static inline void FOC_Compute_SinCos(const uint16_t angle, theta_t *out)
{
	if (angle < PULSE_PI_2)
	{
		out->sin = SINCOS[angle];
		out->cos = SINCOS[PULSE_PI_2 - angle];
	}
	else if (angle < (PULSE_PI_2*2))
	{
		out->sin = SINCOS[(PULSE_PI_2*2) - angle];
		out->cos = -SINCOS[angle - PULSE_PI_2];
	}
	else if (angle < (PULSE_PI_2*3))
	{
		out->sin = -SINCOS[angle - (PULSE_PI_2*2)];
		out->cos = -SINCOS[(PULSE_PI_2*3) - angle];
	}
	else if (angle < (PULSE_PI_2*4))
	{
		out->sin = -SINCOS[(PULSE_PI_2*4) - angle];
		out->cos = SINCOS[angle - (PULSE_PI_2*3)];
	}
}

// ================== Clarke Transform ==================
static inline void FOC_Clarke_Transform(const phase_cur_t *input, alpha_beta_cur_t *output)
{
	output->iAlpha = input->ia;																						// Q12.3
	output->iBeta  = (int16_t)(((int32_t)(input->ia) + 2 * (int32_t)(input->ib)) * divSQRT_3 >> Q15_SHIFT);			// Q12.3
}

// ================== Park Transform ==================
static inline void FOC_Park_Transform(const alpha_beta_cur_t *input, const theta_t *theta, dq_cur_t *output)
{
    output->iD = input->iAlpha * theta->cos + input->iBeta * theta->sin;	// Q12.15
    output->iQ = input->iBeta * theta->cos - input->iAlpha * theta->sin;	// Q12.15
}

// ================== Inverse Park Transform ==================
static inline void FOC_Inverse_Park_Transform(const dq_vol_t *input, const theta_t *theta, alpha_beta_vol_t *output)
{
    int32_t vA = (input->vD * theta->cos - input->vQ * theta->sin) >> Q12_SHIFT;
    int32_t vB = (input->vD * theta->sin + input->vQ * theta->cos) >> Q12_SHIFT;
    vA = clamp_int16(vA);
    vB = clamp_int16(vB);
    output->vAlpha = vA;
    output->vBeta = vB;
}

// ================== SVPWM Generator ==================
static inline void FOC_Svm_Generate_Duty(const alpha_beta_vol_t *input, svpwm_output_t *output)
{
	/* INVERSE CLARKE */
	int32_t tmp = ((int32_t)(input->vAlpha) * SQRT_3) >> Q15_SHIFT;
	int32_t VrA = input->vBeta;
	int32_t VrB = (-(input->vBeta + tmp))/2;
	int32_t VrC = (-(input->vBeta - tmp))/2;

	uint16_t sector = 0;  //sector = aSector + 2*bSector + 4*cSector;
	if (VrA>0) sector += 1; else VrA = -VrA;
	if (VrB>0) sector += 2; else VrB = -VrB;
	if (VrC>0) sector += 4; else VrC = -VrC;

	int16_t T0, T1, T2;

	switch (sector)
	{
		case 5:
		{
			T1 = (VrC * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrA * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T2 + T1 + T0/2;
			output->duty_b = T2 + T0/2;
			output->duty_c = T0/2;
			break;
		}
		case 1:
		{
			T1 = (VrB * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrC * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T1 + T0/2;
			output->duty_b = T2 + T1 + T0/2;
			output->duty_c = T0/2;
			break;
		}
		case 3:
		{
			T1 = (VrA * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrB * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T0/2;
			output->duty_b = T2 + T1 + T0/2;
			output->duty_c = T2 + T0/2;
			break;
		}
		case 2:
		{
			T1 = (VrC * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrA * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T0/2;
			output->duty_b = T1 + T0/2;
			output->duty_c = T2 + T1 + T0/2;
			break;
		}
		case 6:
		{
			T1 = (VrB * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrC * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T2 + T0/2;
			output->duty_b = T0/2;
			output->duty_c = T2 + T1 + T0/2;
			break;
		}
		case 4:
		{
			T1 = (VrA * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T2 = (VrB * _TZ_VDC_SIN_PI_3) >> Q15_SHIFT;
			T0 = _TZ - T1 - T2;
			output->duty_a = T2 + T1 + T0/2;
			output->duty_b = T0/2;
			output->duty_c = T1 + T0/2;
			break;
		}
		default:
		{
			output->duty_a = _TZ >> 1;
			output->duty_b = _TZ >> 1;
			output->duty_c = _TZ >> 1;
			break;
		}
	}

	Motor_Set_Duty(MAX(output->duty_a,MIN_DUTY), MAX(output->duty_b,MIN_DUTY), MAX(output->duty_c,MIN_DUTY));
}

#endif /* HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_H_ */
