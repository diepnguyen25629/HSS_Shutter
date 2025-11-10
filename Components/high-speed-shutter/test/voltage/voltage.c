#include "voltage.h"
#include <high-speed-shutter/motor/motor.h>
#include <high-speed-shutter/analog-hall/analog-hall.h>
#include <high-speed-shutter/drv8316/drv8316.h>
#include <console/log.h>

M_OBS_NODE(voltage_DrvFault)

U_ACTION(voltage_Sync)
U_ACTION(voltage_Enable)
U_ACTION(voltage_Disable)
U_ACTION(voltage_Start)
U_ACTION(voltage_Stop)
U_ACTION(voltage_Calib)
U_INTEGER(voltage_Voltage)

void Test_Voltage_Init(void)
{
	ConsoleCtrl_Init();

	LOG_PRINT("TEST VOLTAGE - HSS DEMO");

	CONSOLE_REGISTER_COMMAND(Console_SyncFields, voltage_Sync);
	CONSOLE_REGISTER_COMMAND(100, voltage_Enable);
	CONSOLE_REGISTER_COMMAND(101, voltage_Disable);
	CONSOLE_REGISTER_COMMAND(102, voltage_Start);
	CONSOLE_REGISTER_COMMAND(103, voltage_Stop);
	CONSOLE_REGISTER_COMMAND(104, voltage_Voltage);
	CONSOLE_REGISTER_COMMAND(105, voltage_Calib);

	Motor_Init();

	M_OBS_NODE_INIT(voltage_DrvFaultNode, 0, CALL_IMMEDIATLY);

	bool ret = false;
	ret = Observer_AttachNode(&motor_nFaultSubject, &voltage_DrvFaultNode);

	if(!ret)
	{
		LOG_PRINT("[TEST] ATTACHED FAIL");
	}
}

M_OBS_NODE_HANDLER(voltage_DrvFault)
{
	LOG_PRINT("nFAULT");
}

