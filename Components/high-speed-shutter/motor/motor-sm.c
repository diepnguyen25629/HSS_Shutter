#include "motor.h"
#include <high-speed-shutter/motor/foc/foc.h>
#include <high-speed-shutter/drv8316/define.h>
#include <high-speed-shutter/drv8316/drv8316.h>
#include <high-speed-shutter/analog-hall/analog-hall.h>
//#include <motor/monitor/monitor.h>
#include <console/log.h>
#include <console/controller.h>

#define AMP_CALIB_HALL	7000LL

static int16_t angle_ref = 0;
static bool enable_logging = false;

STATE_BODY(MOTOR_STARTUP)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] STARTUP");
		Drv8316_Init();
		Motor_Init_Params();
//		Monitor_Init();

		M_OBS_NODE_INIT(motor_drvResponseNode, sizeof(uint16_t), PUSH_TO_QUEUE);
		Observer_AttachNode(&Drv8316_CompleteSubject, &motor_drvResponseNode);

		LL_GPIO_ResetOutputPin(nSLEEP_GPIO_Port, nSLEEP_Pin);
		SM_TIMEOUT_START(motorMachine, 1, 1);
		return;
	}
	TIMEOUT_() {
		SM_SWITCH(MOTOR_CONFIG_DRV);
		LL_GPIO_SetOutputPin(nSLEEP_GPIO_Port, nSLEEP_Pin);
		return;
	}
}

STATE_BODY(MOTOR_CONFIG_DRV)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] CONFIG DRV");
		motor.commandStatus = DRV_NONE;
		Motor_Enable();
		SM_TIMEOUT_START(motorMachine, 2, 1);
		return;
	}
	TIMEOUT_()
	{
		SM_POST(motorMachine, MOTOR_DRV_RESPOND_OK);
		return;
	}
	TRANSITION_(MOTOR_DRV_RESPOND_OK)
	{
		switch (motor.commandStatus) {
		case DRV_NONE:
			motor.commandStatus = DRV_UNLOCK_REGS;
			Drv8316_Write_Command(ADDR_CONTROL_REG_1, UNLOCK_REGS);
			break;
		case DRV_UNLOCK_REGS:
			motor.commandStatus = DRV_WRITE_CR2_REG;
			Drv8316_Write_Command(ADDR_CONTROL_REG_2, SLEW_200|MODE_3_PWM);
			break;
		case DRV_WRITE_CR2_REG:
			motor.commandStatus = DRV_WRITE_CR3_REG;
			Drv8316_Write_Command(ADDR_CONTROL_REG_3, OTW_REP_EN);
			break;
		case DRV_WRITE_CR3_REG:
			motor.commandStatus = DRV_WRITE_CR5_REG;
			Drv8316_Write_Command(ADDR_CONTROL_REG_5, CSA_GAIN_1_20);
			break;
		case DRV_WRITE_CR5_REG:
			motor.commandStatus = DRV_WRITE_CR10_REG;
			Drv8316_Write_Command(ADDR_CONTROL_REG_10, DLYCMP_EN|DLY_TARGET_2_4_US);
			break;
		case DRV_WRITE_CR10_REG:
			motor.commandStatus = DRV_LOCK_REGS;
			Drv8316_Write_Command(ADDR_CONTROL_REG_1, LOCK_REGS);
			break;
		case DRV_LOCK_REGS:
			motor.commandStatus = DRV_NONE;
			SM_SWITCH(MOTOR_READY);
			break;
		default:
			break;
		}
		return;
	}
	TRANSITION_(MOTOR_DRV_FAULT, MOTOR_FAULT_CHECK)
	{
		return;
	}
}

STATE_BODY(MOTOR_CALIB_CURRENT)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] CALIB CURRENT");
		Motor_Register_Callback(&Motor_Calib);
		return;
	}

	TRANSITION_(MOTOR_DRV_CALIB_CURRENT_DONE, MOTOR_CALIB_HALL)
	{
		LOG_PRINTF("[MOTOR_SM] CUR OFFSET A %d", motor.iPhase.iaOffset);
		LOG_PRINTF("[MOTOR_SM] CUR OFFSET B %d", motor.iPhase.ibOffset);
		return;
	}
}

STATE_BODY(MOTOR_CALIB_HALL)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] CALIB HALL");
		M_TASK_STOP(ConsoleCtrl_PlotTask);
		Motor_Register_Callback(NULL);
		SM_TIMEOUT_START(motorMachine, 1);
		return;
	}
	TIMEOUT_()
	{
		if(enable_logging)
		{
			LOG_PRINTF("%d-%d-%d-%d", 	analogHall.rawFilter.hA,
										analogHall.rawFilter.hB,
										analogHall.rawFilter.hC,
										angle_ref);
//			MC_PLOT(0, analogHall.rawFilter.hA);
//			MC_PLOT(1, analogHall.rawFilter.hB);
//			MC_PLOT(2, analogHall.rawFilter.hC);
//			MC_PLOT(3, motor.svmOut.duty_a);
//			MC_PLOT(4, motor.svmOut.duty_b);
//			MC_PLOT(5, motor.svmOut.duty_c);
//			MC_PLOT(7, angle_ref);
		}
		angle_ref+=1;
		// angle_ref range: 0-2047
		// sin - cos range: 0-4095
		FOC_Compute_SinCos((angle_ref % 2048), &motor.theta);
		motor.vAB.vAlpha = (AMP_CALIB_HALL * motor.theta.cos) >> Q12_SHIFT;
		motor.vAB.vBeta = (AMP_CALIB_HALL * motor.theta.sin) >> Q12_SHIFT;

		FOC_Svm_Generate_Duty(&motor.vAB, &motor.svmOut);
		if(angle_ref >= 4096)
		{
			enable_logging = true;
			SM_TIMEOUT_START(motorMachine, 50);
			if(angle_ref >= 8192)
			{
				SM_SWITCH(MOTOR_READY);
			}
		}
	}
	EXIT_()
	{
		SM_TIMEOUT_STOP(motorMachine);
		enable_logging = false;
		angle_ref = 0;
		motor.vAB.vAlpha = 0;
		motor.vAB.vBeta = 0;
		FOC_Svm_Generate_Duty(&motor.vAB, &motor.svmOut);
		Motor_Register_Callback(&Motor_Update_Null);
		M_TASK_START(ConsoleCtrl_PlotTask, TIME_PLOT);
	}
}

STATE_BODY(MOTOR_READY)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] READY");
//		AlgoCtrl_Reset();
		return;
	}
	TRANSITION_(MOTOR_DRV_CALIB, MOTOR_CALIB_CURRENT)
	{
		return;
	}
	TRANSITION_(MOTOR_DRV_START, MOTOR_RUNNING)
	{
//		Monitor_Reset(); // Clear Fault
		return;
	}
	TRANSITION_(MOTOR_DRV_FAULT, MOTOR_FAULT_CHECK)
	{
		return;
	}
	TRANSITION_(MOTOR_DRV_DISABLE, MOTOR_FAULT_CHECK)
	{
		return;
	}
}

STATE_BODY(MOTOR_RUNNING)
{
	ENTER_()
	{
		LOG_PRINT("[MOTOR_SM] RUNNING");
//		Monitor_Start();
		Motor_Register_Callback(&Motor_ExecuteFOC);
		return;
	}

	TRANSITION_(MOTOR_DRV_STOP, MOTOR_READY)
	{
		return;
	}

	TRANSITION_(MOTOR_DRV_FAULT, MOTOR_FAULT_CHECK)
	{
		return;
	}
	EXIT_() {
		Motor_Register_Callback(&Motor_Update_Null);
		motor.vAB.vAlpha = 0;
		motor.vAB.vBeta = 0;
		FOC_Svm_Generate_Duty(&motor.vAB, &motor.svmOut);
//		Monitor_Stop();
		SM_TIMEOUT_STOP(motorMachine);
	}
}

STATE_BODY(MOTOR_FAULT_CHECK) { // TODO:
	ENTER_() {
		LOG_PRINT("[MOTOR_SM] FAULT_CHECK");
		Motor_Update_Torque(0);
		motor.commandStatus = DRV_READ_STT_1_REG;
		Drv8316_Read_Command(ADDR_STATUS_REG_1);
		SM_TIMEOUT_START(motorMachine, 5, 1);
		return;
	}
	TRANSITION_(MOTOR_DRV_RESPOND_FAULT)
	{
		//TODO
		return;
	}
	TIMEOUT_()
	{
//		LOG_PRINT("Fault");
//		LOG_PRINTF("REG0: %x", motor.faultStatus[0]);
//		LOG_PRINTF("REG1: %x", motor.faultStatus[1]);
//		LOG_PRINTF("REG2: %x", motor.faultStatus[2]);
		Drv8316_Read_Command(ADDR_STATUS_REG_2);
		return;
	}
	TRANSITION_(MOTOR_DRV_ENABLE, MOTOR_CONFIG_DRV) {
		return;
	}
}

