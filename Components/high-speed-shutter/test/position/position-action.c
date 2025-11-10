#include "position.h"
#include <high-speed-shutter/motor/motor.h>
#include <console/log.h>

log_data_buffer_t log_buffer;
int32_t i = 0;
U_ACTION_HANDLER(position_Sync)
{
	ConsoleCtrl_UpdateIntField(104, motor.setPosition);
	ConsoleCtrl_UpdateIntField(106, algoCtrl.kP);
	ConsoleCtrl_UpdateIntField(107, algoCtrl.kD);
	ConsoleCtrl_UpdateIntField(108, algoCtrl.kI);
	ConsoleCtrl_UpdateIntField(109, algoCtrl.A);
	ConsoleCtrl_UpdateIntField(110, algoCtrl.V);
}

M_TASK_HANDLER(square_23deg)
{
	static uint8_t count = 0;
	if(count == 0)
	{
		Motor_Update_Position(motor.setPosition + 523);
		count = 1;
	}
	else
	{
		Motor_Update_Position(motor.setPosition - 523);
		count = 0;
	}
}

M_TASK_HANDLER(log_data)
{
		LOG_PRINTF("%d, %d, %d, %d, %d, %d",
				log_buffer.dataBuffer[i].angle,
				log_buffer.dataBuffer[i].D_term,
				log_buffer.dataBuffer[i].I_term,
				log_buffer.dataBuffer[i].d_term,
				log_buffer.dataBuffer[i].P_term,
				log_buffer.dataBuffer[i].out);
		i++;
}

U_ACTION_HANDLER(position_Enable)
{
	LOG_PRINT("Enable");
	Motor_Enable();
}

U_ACTION_HANDLER(position_Disable)
{
	LOG_PRINT("Disable");
	Motor_Disable();
}

U_ACTION_HANDLER(position_Start)
{
	LOG_PRINT("Start");
	SM_POST(motorMachine, MOTOR_DRV_START);
}

U_ACTION_HANDLER(position_Stop)
{
	LOG_PRINT("Stop");
//	Motor_Update_Torque(0);
	PID_Reset(&motor.posCtrl);
	M_TASK_STOP(square_23degTask);
//	M_TASK_STOP(log_dataTask);
	SM_POST(motorMachine, MOTOR_DRV_STOP);

}

U_ACTION_HANDLER(position_Calib)
{
	LOG_PRINT("Calib");
	SM_POST(motorMachine, MOTOR_DRV_CALIB);
}

U_ACTION_HANDLER(position_SquareProfile)
{
	LOG_PRINT("SQUARE 23 DEGREE");
	log_buffer.log_state = 1;
	M_TASK_START(square_23degTask, 50, 5);
}

U_ACTION_HANDLER(position_LogData)
{
	LOG_PRINT("LOG DATA");
	log_buffer.count = 0;
	M_TASK_START(log_dataTask, 100, 600);
//	M_TASK_START(log_dataTask, 5000, 1);
}

U_INTEGER_HANDLER(position_NewPos)
{
	LOG_PRINTF("New Position: %d", value);
	Motor_Update_Position(value);
}

U_INTEGER_HANDLER(position_Kp)
{
	LOG_PRINTF("KP: %d", value);
	algoCtrl.kP = value;
}

U_INTEGER_HANDLER(position_Kd)
{
	LOG_PRINTF("KD: %d", value);
	algoCtrl.kD = value;
}

U_INTEGER_HANDLER(position_Ki)
{
	LOG_PRINTF("KI: %d", value);
	algoCtrl.kI = value;
}

U_INTEGER_HANDLER(position_Accel)
{
	LOG_PRINTF("ACCEL: %d", value);
	algoCtrl.A = value;
}

U_INTEGER_HANDLER(position_Velocity)
{
	LOG_PRINTF("VELOCITY: %d", value);
	algoCtrl.V = value;
}
