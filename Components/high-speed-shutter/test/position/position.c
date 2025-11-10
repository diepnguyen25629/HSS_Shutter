#include "position.h"
#include <high-speed-shutter/motor/motor.h>
#include <high-speed-shutter/analog-hall/analog-hall.h>
#include <high-speed-shutter/drv8316/drv8316.h>
#include <console/log.h>

M_OBS_NODE(position_DrvFault)

U_ACTION(position_Sync)
U_ACTION(position_Enable)
U_ACTION(position_Disable)
U_ACTION(position_Start)
U_ACTION(position_Stop)
U_ACTION(position_Calib)
U_ACTION(position_SquareProfile)
U_ACTION(position_LogData)

U_INTEGER(position_NewPos)

U_INTEGER(position_Kp)
U_INTEGER(position_Kd)
U_INTEGER(position_Ki)

U_INTEGER(position_Accel)
U_INTEGER(position_Velocity)

M_TASK(sync)
M_TASK(square_23deg)
M_TASK(log_data)

void Test_Position_Init(void)
{
	ConsoleCtrl_Init();

	LOG_PRINT("TEST POSITION - HSS DEMO");

	CONSOLE_REGISTER_COMMAND(Console_SyncFields, position_Sync);
	CONSOLE_REGISTER_COMMAND(100, position_Enable);
	CONSOLE_REGISTER_COMMAND(101, position_Disable);
	CONSOLE_REGISTER_COMMAND(102, position_Start);
	CONSOLE_REGISTER_COMMAND(103, position_Stop);
	CONSOLE_REGISTER_COMMAND(104, position_NewPos);
	CONSOLE_REGISTER_COMMAND(105, position_Calib);

	CONSOLE_REGISTER_COMMAND(106, position_Kp);
	CONSOLE_REGISTER_COMMAND(107, position_Kd);
	CONSOLE_REGISTER_COMMAND(108, position_Ki);
	CONSOLE_REGISTER_COMMAND(109, position_Accel);
	CONSOLE_REGISTER_COMMAND(110, position_Velocity);

	CONSOLE_REGISTER_COMMAND(111, position_SquareProfile);
	CONSOLE_REGISTER_COMMAND(112, position_LogData);

	Motor_Init();

	M_OBS_NODE_INIT(position_DrvFaultNode, 0, CALL_IMMEDIATLY);
	M_TASK_INIT(syncTask);
	M_TASK_INIT(square_23degTask);
	M_TASK_INIT(log_dataTask);
	M_TASK_START(syncTask, 100);

	bool ret = false;
	ret = Observer_AttachNode(&motor_nFaultSubject, &position_DrvFaultNode);

	if(!ret)
	{
		LOG_PRINT("[TEST] ATTACHED FAIL");
	}
}

M_OBS_NODE_HANDLER(position_DrvFault)
{
	LOG_PRINT("nFAULT");
}

M_TASK_HANDLER(sync)
{
	position_SyncCommandHandler_();
}
