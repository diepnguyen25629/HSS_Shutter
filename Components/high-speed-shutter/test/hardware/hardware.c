#include "hardware.h"
#include <high-speed-shutter/drv8316/drv8316.h>
#include <high-speed-shutter/motor/motor.h>
#include <console/log.h>

M_OBS_NODE(hardwareTest_Drv)
M_OBS_NODE(hardwareTest_Motor_Fault)

U_ACTION(hardwareTest_Enable)
U_ACTION(hardwareTest_Disable)

U_ACTION(hardwareTest_Read_Status_1)
U_ACTION(hardwareTest_Read_Status_2)

U_ACTION(hardwareTest_Drv_Read_CR2)
U_ACTION(hardwareTest_Drv_Write_CR2)

U_ACTION(hardwareTest_Drv_Read_CR5)
U_ACTION(hardwareTest_Drv_Write_CR5)

U_ACTION(hardwareTest_Drv_Read_CR10)
U_ACTION(hardwareTest_Drv_Write_CR10)

U_ACTION(hardwareTest_Drv_Unlock_Regs)
U_ACTION(hardwareTest_Drv_Lock_Regs)

U_ACTION(hardwareTest_PWM_A)
U_ACTION(hardwareTest_PWM_B)
U_ACTION(hardwareTest_PWM_C)
U_ACTION(hardwareTest_PWM_ABC)


void Test_Hardware_Init()
{
	ConsoleCtrl_Init();

	LOG_PRINT("TEST HARDWARE - HSS DEMO");

	CONSOLE_REGISTER_COMMAND(100, hardwareTest_Drv_Unlock_Regs);
	CONSOLE_REGISTER_COMMAND(101, hardwareTest_Drv_Lock_Regs);

	CONSOLE_REGISTER_COMMAND(102, hardwareTest_Read_Status_1);
	CONSOLE_REGISTER_COMMAND(103, hardwareTest_Read_Status_2);

	CONSOLE_REGISTER_COMMAND(104, hardwareTest_Drv_Read_CR2);
	CONSOLE_REGISTER_COMMAND(105, hardwareTest_Drv_Write_CR2);
	CONSOLE_REGISTER_COMMAND(106, hardwareTest_Drv_Read_CR5);
	CONSOLE_REGISTER_COMMAND(107, hardwareTest_Drv_Write_CR5);
	CONSOLE_REGISTER_COMMAND(108, hardwareTest_Drv_Read_CR10);
	CONSOLE_REGISTER_COMMAND(109, hardwareTest_Drv_Write_CR10);

	CONSOLE_REGISTER_COMMAND(110, hardwareTest_Enable);
	CONSOLE_REGISTER_COMMAND(111, hardwareTest_Disable);
	CONSOLE_REGISTER_COMMAND(112, hardwareTest_PWM_A);
	CONSOLE_REGISTER_COMMAND(113, hardwareTest_PWM_B);
	CONSOLE_REGISTER_COMMAND(114, hardwareTest_PWM_C);
	CONSOLE_REGISTER_COMMAND(115, hardwareTest_PWM_ABC);

	Drv8316_Init();
	Motor_Init_Params();
//	Hall_Init();

	M_OBS_NODE_INIT(hardwareTest_DrvNode, sizeof(uint16_t), PUSH_TO_QUEUE);
	M_OBS_NODE_INIT(hardwareTest_Motor_FaultNode, 0, CALL_IMMEDIATLY);

	bool ret = false;
	ret = Observer_AttachNode(&Drv8316_CompleteSubject, &hardwareTest_DrvNode);
//	ret &= Observer_AttachNode(&motor_nFaultSubject, &hardwareTest_Motor_FaultNode);

	if(!ret)
	{
		LOG_PRINT("[TEST] ATTACHED FAIL");
	}
}

M_OBS_NODE_HANDLER(hardwareTest_Drv)
{
	uint16_t* payload = (uint16_t*) data;

	uint8_t ic_status = ((*payload) >> 8U) & 0xFF;
	uint8_t data_ = (*payload) & 0xFF;
	LOG_PRINTF("[TEST] IC-STT %x", ic_status);
	LOG_PRINTF("[TEST] DATA: %x", data_);
}

M_OBS_NODE_HANDLER(hardwareTest_Motor_Fault)
{
	LOG_PRINT("Motor Fault");
}
