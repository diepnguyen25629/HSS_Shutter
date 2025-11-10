#include "hardware.h"
#include <console/log.h>
#include <high-speed-shutter/motor/motor.h>
#include <high-speed-shutter/drv8316/drv8316.h>
#include <high-speed-shutter/drv8316/define.h>

#define DUTY	100

U_ACTION_HANDLER(hardwareTest_Enable)
{
	LOG_PRINT("[USER] ENABLE");
	Motor_Enable();
}

U_ACTION_HANDLER(hardwareTest_Disable)
{
	LOG_PRINT("[USER] DISABLE");
	Motor_Disable();
}

U_ACTION_HANDLER(hardwareTest_Read_Status_1)
{
	LOG_PRINT("[USER] READ STATUS 1 REG");
	Drv8316_Read_Command(ADDR_STATUS_REG_1);
}

U_ACTION_HANDLER(hardwareTest_Read_Status_2)
{
	LOG_PRINT("[USER] READ STATUS 2 REG");
	Drv8316_Read_Command(ADDR_STATUS_REG_2);
}

U_ACTION_HANDLER(hardwareTest_Drv_Read_CR2)
{
	LOG_PRINT("[USER] READ CR2 REG");
	Drv8316_Read_Command(ADDR_CONTROL_REG_2);
}

U_ACTION_HANDLER(hardwareTest_Drv_Read_CR5)
{
	LOG_PRINT("[USER] READ CR5 REG");
	Drv8316_Read_Command(ADDR_CONTROL_REG_5);
}

U_ACTION_HANDLER(hardwareTest_Drv_Read_CR10)
{
	LOG_PRINT("[USER] READ CR10 REG");
	Drv8316_Read_Command(ADDR_CONTROL_REG_10);
}

U_ACTION_HANDLER(hardwareTest_Drv_Write_CR2)
{
	uint8_t data = SLEW_50|MODE_3_PWM;
	Drv8316_Write_Command(ADDR_CONTROL_REG_2, data);
	LOG_PRINTF("[USER] WRITE CR2 REG %x", data);
}

U_ACTION_HANDLER(hardwareTest_Drv_Write_CR5)
{
	uint8_t data = CSA_GAIN_1_20;
	Drv8316_Write_Command(ADDR_CONTROL_REG_5, data);
	LOG_PRINTF("[USER] WRITE CR5 REG %x", data);
}

U_ACTION_HANDLER(hardwareTest_Drv_Write_CR10)
{
	uint8_t data = DLYCMP_EN|DLY_TARGET_2_4_US;;
	Drv8316_Write_Command(ADDR_CONTROL_REG_10, data);
	LOG_PRINTF("[USER] WRITE CR10 REG %x", data);
}

U_ACTION_HANDLER(hardwareTest_Drv_Unlock_Regs)
{
	uint8_t data = UNLOCK_REGS;
	Drv8316_Write_Command(ADDR_CONTROL_REG_1, data);
	LOG_PRINT("[USER] UNLOCK");
}

U_ACTION_HANDLER(hardwareTest_Drv_Lock_Regs)
{
	uint8_t data = LOCK_REGS;
	Drv8316_Write_Command(ADDR_CONTROL_REG_1, data);
	LOG_PRINT("[USER] LOCK");
}

U_ACTION_HANDLER(hardwareTest_PWM_A)
{
	LOG_PRINT("[USER] PHASE A");
	Motor_Set_Duty((_TZ >> 1) + DUTY, (_TZ >> 1) - DUTY, (_TZ >> 1) - DUTY);
}

U_ACTION_HANDLER(hardwareTest_PWM_B)
{
	LOG_PRINT("[USER] PHASE B");
	Motor_Set_Duty((_TZ >> 1) - DUTY, (_TZ >> 1) + DUTY, (_TZ >> 1) - DUTY);
}

U_ACTION_HANDLER(hardwareTest_PWM_C)
{
	LOG_PRINT("[USER] PHASE C");
	Motor_Set_Duty((_TZ >> 1) - DUTY, (_TZ >> 1) - DUTY, (_TZ >> 1) + DUTY);
}

U_ACTION_HANDLER(hardwareTest_PWM_ABC)
{
	LOG_PRINT("[USER] PWM ABC");
	Motor_Set_Duty((_TZ >> 1), (_TZ >> 1), (_TZ >> 1));
}
