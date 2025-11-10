/* Includes ------------------------------------------------------------------*/
#include "pid.h"

#if defined (CCMRAM)
#if defined (__ICCARM__)
#pragma location = ".ccmram"
#elif defined (__CC_ARM) || defined(__GNUC__)
__attribute__((section(".ccmram")))
#endif
#endif

void PID_Init(pid_ctrl_t *pid)
{
    pid->wIntegralTerm = 0;
    pid->wPrevProcessVarError = 0;
}

void PID_Reset(pid_ctrl_t *pid) {
    pid->wIntegralTerm = 0;
    pid->wPrevProcessVarError = 0;
}

void PID_Set_Gains(pid_ctrl_t *pid, int16_t kp, int16_t ki, int16_t kd, uint16_t kp_div_pow2, uint16_t ki_div_pow2, uint16_t kd_div_pow2)
{
    pid->hKpGain = kp;
    pid->hKiGain = ki;
    pid->hKdGain = kd;

    pid->hKpDivisorPOW2 = kp_div_pow2;
    pid->hKiDivisorPOW2 = ki_div_pow2;
    pid->hKdDivisorPOW2 = kd_div_pow2;

    pid->hKpDivisor = (1UL << kp_div_pow2);
    pid->hKiDivisor = (1UL << ki_div_pow2);
    pid->hKdDivisor = (1UL << kd_div_pow2);

    pid->wUpperIntegralLimit = (int32_t)INT16_MAX * (int32_t)pid->hKiDivisor;
    pid->wLowerIntegralLimit = (int32_t)(-INT16_MAX) * (int32_t)pid->hKiDivisor;
}

void PID_Set_Limits(pid_ctrl_t *pid, int16_t out_max, int16_t out_min)
{
    pid->hUpperOutputLimit = out_max;
    pid->hLowerOutputLimit = out_min;
}

int16_t PI_Ctrl_Update(pid_ctrl_t* pid, int32_t wProcessVarError)
{
    int32_t wProportional_Term = 0;
    int32_t wIntegral_Term = 0;
    int32_t wOutput_32 = 0;
    int32_t wIntegral_sum_temp = 0;
    int32_t wDischarge = 0;
    int32_t hUpperOutput_Limit = pid->hUpperOutputLimit;
    int32_t hLowerOutput_Limit = pid->hLowerOutputLimit;
    int16_t returnValue = 0;

    /* Proportional term computation*/
    wProportional_Term = pid->hKpGain * wProcessVarError;

    /* Integral term computation */
    if (0 == pid->hKiGain)
    {
    	pid->wIntegralTerm = 0;
    }
    else
    {
      wIntegral_Term = pid->hKiGain * wProcessVarError;
      wIntegral_sum_temp = pid->wIntegralTerm + wIntegral_Term;

      if (wIntegral_sum_temp < 0)
      {
        if (pid->wIntegralTerm > 0)
        {
          if (wIntegral_Term > 0)
          {
            wIntegral_sum_temp = INT32_MAX;
          }
          else
          {
            /* Nothing to do */
          }
        }
        else
        {
          /* Nothing to do */
        }
      }
      else
      {
        if (pid->wIntegralTerm < 0)
        {
          if (wIntegral_Term < 0)
          {
            wIntegral_sum_temp = -INT32_MAX;
          }
          else
          {
            /* Nothing to do */
          }
        }
        else
        {
          /* Nothing to do */
        }
      }

      if (wIntegral_sum_temp > pid->wUpperIntegralLimit)
      {
        pid->wIntegralTerm = pid->wUpperIntegralLimit;
      }
      else if (wIntegral_sum_temp < pid->wLowerIntegralLimit)
      {
    	  pid->wIntegralTerm = pid->wLowerIntegralLimit;
      }
      else
      {
    	  pid->wIntegralTerm = wIntegral_sum_temp;
      }
    }

#ifndef FULL_MISRA_C_COMPLIANCY_PID_REGULATOR
    /* WARNING: the below instruction is not MISRA compliant, user should verify
               that Cortex-M3 assembly instruction ASR (arithmetic shift right)
               is used by the compiler to perform the shifts (instead of LSR
               logical shift right)*/
    //cstat !MISRAC2012-Rule-1.3_n !ATH-shift-neg !MISRAC2012-Rule-10.1_R6
    wOutput_32 = (wProportional_Term >> pid->hKpDivisorPOW2) + (pid->wIntegralTerm >> pid->hKiDivisorPOW2);
#else
    wOutput_32 = (wProportional_Term / (int32_t)pid->hKpDivisor)
              + (wIntegralTerm / (int32_t)pid->hKiDivisor);
#endif

    if (wOutput_32 > hUpperOutput_Limit)
    {
      wDischarge = hUpperOutput_Limit - wOutput_32;
      wOutput_32 = hUpperOutput_Limit;
    }
    else if (wOutput_32 < hLowerOutput_Limit)
    {
      wDischarge = hLowerOutput_Limit - wOutput_32;
      wOutput_32 = hLowerOutput_Limit;
    }
    else
    {
      /* Nothing to do here */
    }

    pid->wIntegralTerm += wDischarge << pid->hKiDivisorPOW2;
    returnValue = (int16_t)wOutput_32;
    return (returnValue);
}

#if defined (CCMRAM)
#if defined (__ICCARM__)
#pragma location = ".ccmram"
#elif defined (__CC_ARM) || defined(__GNUC__)
__attribute__((section(".ccmram")))
#endif
#endif

int16_t PID_Ctrl_Update(pid_ctrl_t* pid, int32_t wProcessVarError)
{
    int32_t wDifferential_Term;
    int32_t wDeltaError;
    int32_t wTemp_output;
    int16_t returnValue;

    if (0 == pid->hKdGain) /* derivative terms not used */
    {
      wTemp_output = PI_Ctrl_Update(pid, wProcessVarError);
    }
    else
    {
      wDeltaError = wProcessVarError - pid->wPrevProcessVarError;
      wDifferential_Term = pid->hKdGain * wDeltaError;

#ifndef FULL_MISRA_C_COMPLIANCY_PID_REGULATOR
      /* WARNING: the below instruction is not MISRA compliant, user should verify
         that Cortex-M3 assembly instruction ASR (arithmetic shift right)
         is used by the compiler to perform the shifts (instead of LSR
         logical shift right)*/
      //cstat !MISRAC2012-Rule-1.3_n !ATH-shift-neg !MISRAC2012-Rule-10.1_R6
      wDifferential_Term >>= pid->hKdDivisorPOW2;
#else
      wDifferential_Term /= ((int32_t)pid->hKdDivisor);
#endif

      pid->wPrevProcessVarError = wProcessVarError;

      wTemp_output = PI_Ctrl_Update(pid, wProcessVarError) + wDifferential_Term;

      if (wTemp_output > pid->hUpperOutputLimit)
      {
        wTemp_output = pid->hUpperOutputLimit;
      }
      else if (wTemp_output < pid->hLowerOutputLimit)
      {
        wTemp_output = pid->hLowerOutputLimit;
      }
      else
      {
        /* Nothing to do */
      }
    }
    returnValue = (int16_t) wTemp_output;
    return (returnValue);
}
