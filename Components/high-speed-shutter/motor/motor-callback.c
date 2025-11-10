#include "motor.h"
#include <high-speed-shutter/motor/foc/foc.h>
#include <high-speed-shutter/analog-hall/analog-hall.h>
#include <console/log.h>
#include "stdlib.h"

extern a_hall_t analogHall;
static const int16_t M_Q15[2][3] = {
    { -22459, 8074,  12080 },
    {  2442, -20107, 17447 }
};
Algo_ctrl_t algoCtrl = {.powerMaxVal = 32500};

//const uint16_t atan_table[257] = {
//		0, 1, 2, 3, 5, 6, 7, 8, 10, 11, 12, 13, 15, 16, 17, 19, 20, 21, 22, 24, 25, 26, 27, 29, 30, 31, 32, 34, 35, 36, 38, 39, 40, 41, 43, 44, 45, 46, 48, 49, 50, 51, 53, 54, 55, 56, 57, 59, 60, 61, 62, 64, 65, 66, 67, 68, 70, 71, 72, 73, 75, 76, 77, 78, 79, 81, 82, 83, 84, 85, 87, 88, 89, 90, 91, 92, 94, 95, 96, 97, 98, 99, 101, 102, 103, 104, 105, 106, 107, 109, 110, 111, 112, 113, 114, 115, 116, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 191, 192, 193, 194, 195, 196, 197, 198, 198, 199, 200, 201, 202, 203, 203, 204, 205, 206, 207, 208, 208, 209, 210, 211, 212, 212, 213, 214, 215, 216, 216, 217, 218, 219, 220, 220, 221, 222, 223, 223, 224, 225, 226, 226, 227, 228, 229, 229, 230, 231, 232, 232, 233, 234, 235, 235, 236, 237, 237, 238, 239, 239, 240, 241, 242, 242, 243, 244, 244, 245, 246, 246, 247, 248, 248, 249, 250, 250, 251, 252, 252, 253, 254, 254, 255, 256
//};
//
//static inline uint16_t atan2_lut_q15(int16_t y, int16_t x)
//{
//    int32_t abs_y = abs(y);
//    int32_t abs_x = abs(x);
//    uint16_t angle;
//
//    // avoid divide to 0
//    if (abs_x == 0 && abs_y == 0)
//        return 0;
//
//    // region 0..π/4 lookup
//    if (abs_y < abs_x)
//        angle = atan_table[(abs_y * 256) / abs_x];
//    else
//        angle = (THETA_FULL_SCALE >> 2) - atan_table[(abs_x * 256) / abs_y]; // π/2 - atan(x/y)
//
//    if (x >= 0 && y >= 0) {
//        // quadrant I
//        return angle;
//    } else if (x < 0 && y >= 0) {
//        // quadrant II
//        return (THETA_FULL_SCALE >> 1) - angle;
//    } else if (x < 0 && y < 0) {
//        // quadrant III
//        return (THETA_FULL_SCALE >> 1) + angle;
//    } else {
//        // quadrant IV
//        return THETA_FULL_SCALE - angle;
//    }
//}

static inline int16_t normalize_to_q15(int16_t raw, int16_t offset, int16_t amp)
{
    int32_t tmp = ((int32_t)raw - offset) * 16384 / amp;
    if (tmp > 32767) tmp = 32767;
    if (tmp < -32768) tmp = -32768;
    return (int16_t)tmp;
}

void Motor_Update_Null(void)
{
	MC_PLOT(2, analogHall.rawFilter.hA);
	MC_PLOT(3, analogHall.rawFilter.hB);
	MC_PLOT(4, analogHall.rawFilter.hC);
#ifndef TEST_HARDWARE
	MC_PLOT(0, motor.adcVal.val_1);
	MC_PLOT(1, motor.adcVal.val_2);

	motor.vAB.vAlpha = 0;
	motor.vAB.vBeta = 0;

	FOC_Svm_Generate_Duty(&motor.vAB, &motor.svmOut);
#elif defined(TEST_HARDWARE)
	MC_PLOT(0, motor.adcVal.val_1);
	MC_PLOT(1, motor.adcVal.val_2);
#endif
}

void Motor_ExecuteFOC(void)
{
	/*FOC Voltage Based*/
    analogHall.norm.hA = normalize_to_q15(analogHall.rawFilter.hA, analogHall.offset.hA, analogHall.amplitude.hA);
    analogHall.norm.hB = normalize_to_q15(analogHall.rawFilter.hB, analogHall.offset.hB, analogHall.amplitude.hB);
    analogHall.norm.hC = normalize_to_q15(analogHall.rawFilter.hC, analogHall.offset.hC, analogHall.amplitude.hC);

    int32_t alpha = ((int32_t)M_Q15[0][0]*analogHall.norm.hA + (int32_t)M_Q15[0][1]*analogHall.norm.hB + (int32_t)M_Q15[0][2]*analogHall.norm.hC) >> Q15_SHIFT;
    int32_t beta  = ((int32_t)M_Q15[1][0]*analogHall.norm.hA + (int32_t)M_Q15[1][1]*analogHall.norm.hB + (int32_t)M_Q15[1][2]*analogHall.norm.hC) >> Q15_SHIFT;

//    int32_t alpha = (int32_t)(analogHall.norm.hA * 2 - analogHall.norm.hB - analogHall.norm.hC)/3;
//    int32_t beta = ((int32_t)(analogHall.norm.hB - analogHall.norm.hC) * divSQRT_3) >> Q15_SHIFT;

    int32_t input_q31 = beta << 16;
    input_q31 |= alpha & 0xFFFF;
    int32_t output_q31;

    LL_CORDIC_WriteData(CORDIC, input_q31);
    output_q31 = (int32_t)LL_CORDIC_ReadData(CORDIC);

    uint16_t angle = (uint16_t)((output_q31 & 0xFFFF) + 0xFFFF);

//    uint16_t angle = atan2_lut_q15((int16_t)beta, (int16_t)alpha);
	FOC_Compute_SinCos((angle >> 5), &motor.theta);

	motor.vDQ.vD = 0;
	motor.vDQ.vQ = motor.setTorque;

	/* inverse Park transformation */
	FOC_Inverse_Park_Transform(&motor.vDQ, &motor.theta, &motor.vAB);
	FOC_Svm_Generate_Duty(&motor.vAB, &motor.svmOut);


	if (++motor.downsampling >= 20)	// 1Khz
	{
 	#if defined(NDEBUG) || defined(TEST_POSITION)
		motor.downsampling = 0;

		/*Position CTRL*/
		int32_t temp = (int32_t)(angle >> 3);
		int16_t delta = temp - motor.preAngle;
		motor.preAngle = temp;
		if (delta > 4096) delta -= 8192;
		else if (delta < -4096) delta += 8192;
		motor.position += delta;

		/*Generator*/
		int32_t nextVel = gGenerate(&motor.gen);
		motor.aRef = nextVel - motor.vRef;
		motor.vRef = nextVel;
		motor.pRef += motor.vRef;

		motor.setPosition = motor.pRef >> SCALE; //>>ZOOM_SCALE;

		/*position regulation*/
		// kp = 2500, kD = 20000 A = 1000, V = 8000, Zoom Scale 4
		int32_t ep = motor.setPosition - motor.position;
		if (abs(ep) < 3) {ep = 0; motor.d_term = 0;}
		motor.d_term = ep - motor.preErr;
//		if (abs(motor.d_term ) < 15) motor.d_term = 0;
		int32_t ret;

		motor.P_term = ((algoCtrl.kP * ep) >> POS_KP_LOG);
		motor.D_term = ((algoCtrl.kD * motor.d_term) >> POS_KD_LOG);
		motor.I_term = motor.preIterm + ((algoCtrl.kI * ep) >> POS_KI_LOG);
		motor.preIterm = motor.I_term;
	    if (motor.gen.state_ == gRising) {
	    	ret = motor.P_term;
	    } else {
	    	ret =  motor.P_term + motor.D_term + motor.I_term;
	    }
		motor.preErr = ep;
		if(ret >= 32500)ret = 32500;
		else if(ret <= -32500)ret = -32500;

		motor.setTorque = ret;

		if (log_buffer.log_state) {
			if ((log_buffer.count++) < 600) {
				log_buffer.dataBuffer[log_buffer.count].angle = motor.position;
				log_buffer.dataBuffer[log_buffer.count].D_term = motor.D_term;
				log_buffer.dataBuffer[log_buffer.count].I_term = motor.I_term;
				log_buffer.dataBuffer[log_buffer.count].d_term = motor.d_term;
				log_buffer.dataBuffer[log_buffer.count].P_term = motor.P_term;
				log_buffer.dataBuffer[log_buffer.count].out = ret;
			} else {
				log_buffer.log_state = 0;
			}
		}
		MC_PLOT(0, motor.setPosition);
		MC_PLOT(1, motor.position);
		MC_PLOT(2, motor.setTorque);
		MC_PLOT(3, motor.d_term);
	//	MC_PLOT(4, (uint16_t) Hall_GetTheta());
	//	MC_PLOT(5, Monitor_Get_Current_Consumption());
	//	MC_PLOT(6, vel);
	#elif defined(TEST_VOLTAGE)
		MC_PLOT(0, motor.adcVal.val_1);
		MC_PLOT(1, motor.adcVal.val_2);

		MC_PLOT(2, analogHall.raw.hA);
		MC_PLOT(3, analogHall.raw.hB);
		MC_PLOT(4, analogHall.raw.hC);

		MC_PLOT(5, alpha);
		MC_PLOT(6, beta);
		MC_PLOT(7, angle >> 3);
	#endif

	}
//	if (log_data.state) {
//		if ((++log_data.downsamping) >= 20 ) {
//			if ((++log_data.count) <= 2000) {
//				log_data.downsamping = 0;
//				LOG_PRINTF("%d,%d,%d,%d", motor.position, motor.d_term, log_data.P_term, log_data.D_term);
//			} else {
//				log_data.state = 0;
//				log_data.count = 0;
//			}
//		}
//	}
}

void Motor_Calib(void)
{
	static uint8_t count = 0;
	if (count < OFFSET_SAMPLES)
	{
		motor.iPhase.iaOffset += (uint32_t) motor.adcVal.val_1;
		motor.iPhase.ibOffset += (uint32_t) motor.adcVal.val_2;
//		motor.iPhase.icOffset += (uint32_t) motor.adcVal.valueC;
		count++;
	} else
	{
		motor.iPhase.iaOffset /= OFFSET_SAMPLES;
		motor.iPhase.ibOffset /= OFFSET_SAMPLES;
		Motor_Register_Callback(&Motor_Update_Null);
		SM_POST(motorMachine, MOTOR_DRV_CALIB_CURRENT_DONE);
		count = 0;
	}
}
