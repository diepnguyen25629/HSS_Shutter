#ifndef HIGH_SPEED_SHUTTER_TEST_HARDWARE_HARDWARE_H_
#define HIGH_SPEED_SHUTTER_TEST_HARDWARE_HARDWARE_H_

#include <core/engine.h>
#include <core/observer.h>
#include <console/controller.h>

M_OBS_NODE_DEF(hardwareTest_Drv)
M_OBS_NODE_DEF(hardwareTest_Motor_Fault)

U_ACTION_DEF(hardwareTest_Enable)
U_ACTION_DEF(hardwareTest_Disable)

U_ACTION_DEF(hardwareTest_Read_Status_1)
U_ACTION_DEF(hardwareTest_Read_Status_2)

U_ACTION_DEF(hardwareTest_Drv_Read_CR2)
U_ACTION_DEF(hardwareTest_Drv_Write_CR2)

U_ACTION_DEF(hardwareTest_Drv_Read_CR5)
U_ACTION_DEF(hardwareTest_Drv_Write_CR5)

U_ACTION_DEF(hardwareTest_Drv_Read_CR10)
U_ACTION_DEF(hardwareTest_Drv_Write_CR10)

U_ACTION_DEF(hardwareTest_Drv_Unlock_Regs)
U_ACTION_DEF(hardwareTest_Drv_Lock_Regs)

U_ACTION_DEF(hardwareTest_PWM_A)
U_ACTION_DEF(hardwareTest_PWM_B)
U_ACTION_DEF(hardwareTest_PWM_C)
U_ACTION_DEF(hardwareTest_PWM_ABC)

void Test_Hardware_Init();

#endif /* HIGH_SPEED_SHUTTER_TEST_HARDWARE_HARDWARE_H_ */
