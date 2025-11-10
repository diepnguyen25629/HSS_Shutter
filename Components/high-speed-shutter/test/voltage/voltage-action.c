#include "voltage.h"
#include <high-speed-shutter/motor/motor.h>
#include <console/log.h>

U_ACTION_HANDLER(voltage_Sync)
{
	ConsoleCtrl_UpdateIntField(104, motor.setTorque);
}

U_ACTION_HANDLER(voltage_Enable)
{
	LOG_PRINT("Enable");
	Motor_Enable();
}

U_ACTION_HANDLER(voltage_Disable)
{
	LOG_PRINT("Disable");
	Motor_Disable();
}

U_ACTION_HANDLER(voltage_Start)
{
	LOG_PRINT("Start");
	SM_POST(motorMachine, MOTOR_DRV_START);
}

U_ACTION_HANDLER(voltage_Stop)
{
	LOG_PRINT("Stop");
	Motor_Update_Torque(0);
	SM_POST(motorMachine, MOTOR_DRV_STOP);
}

U_ACTION_HANDLER(voltage_Calib)
{
	LOG_PRINT("Calib");
	SM_POST(motorMachine, MOTOR_DRV_CALIB);
}

U_INTEGER_HANDLER(voltage_Voltage)
{
	LOG_PRINTF("Voltage: %d", value);
	Motor_Update_Torque(value);
}
