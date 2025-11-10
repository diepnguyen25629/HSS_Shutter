#ifndef HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_STRUCT_H_
#define HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_STRUCT_H_

#include <stdint.h>

typedef struct AdcValues{
	int16_t val_1;	// iA
    int16_t val_2;	// iB
    int16_t val_3;	// hA
    int16_t val_4;	// hB
    int16_t val_5;	// hC
} adc_val_t;

typedef struct PhaseCurrents{
	int32_t iaOffset;
    int32_t ibOffset;
//    uint32_t icOffset;
	int16_t ia;
    int16_t ib;
//    int16_t ic;
} phase_cur_t;

typedef struct AlphaBetaCurrents{
	int32_t iAlpha;
    int32_t iBeta;
} alpha_beta_cur_t;

typedef struct DQCurrents{
	int32_t iD;
    int32_t iQ;
} dq_cur_t;

typedef struct AlphaBetaVoltages{
	int16_t vAlpha;
    int16_t vBeta;
} alpha_beta_vol_t;

typedef struct DQVoltages{
	int32_t vD;
    int32_t vQ;
} dq_vol_t;

typedef struct ThetaSinCos{
	int16_t sin;
    int16_t cos;
} theta_t;

typedef struct SVPWMOutput{
    int16_t duty_a;
    int16_t duty_b;
    int16_t duty_c;
} svpwm_output_t;

#endif /* HIGH_SPEED_SHUTTER_MOTOR_FOC_FOC_STRUCT_H_ */
