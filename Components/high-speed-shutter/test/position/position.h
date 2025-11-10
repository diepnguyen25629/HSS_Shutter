#ifndef HIGH_SPEED_SHUTTER_TEST_POSITION_POSITION_H_
#define HIGH_SPEED_SHUTTER_TEST_POSITION_POSITION_H_

#include <core/engine.h>
#include <core/observer.h>
#include <console/controller.h>

M_OBS_NODE_DEF(position_DrvFault)
M_TASK_DEF(square_23deg)
M_TASK_DEF(log_data)

U_ACTION_DEF(position_Sync)

U_ACTION_DEF(position_Enable)
U_ACTION_DEF(position_Disable)

U_ACTION_DEF(position_Start)
U_ACTION_DEF(position_Stop)
U_ACTION_DEF(position_Calib)
U_ACTION_DEF(position_SquareProfile)
U_ACTION_DEF(position_LogData)

U_INTEGER_DEF(position_NewPos)

U_INTEGER_DEF(position_Kp)
U_INTEGER_DEF(position_Kd)
U_INTEGER_DEF(position_Ki)

U_INTEGER_DEF(position_Accel)
U_INTEGER_DEF(position_Velocity)

void Test_Position_Init(void);

#endif /* HIGH_SPEED_SHUTTER_TEST_POSITION_POSITION_H_ */
