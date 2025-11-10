#ifndef HIGH_SPEED_SHUTTER_TEST_VOLTAGE_VOLTAGE_H_
#define HIGH_SPEED_SHUTTER_TEST_VOLTAGE_VOLTAGE_H_

#include <core/engine.h>
#include <core/observer.h>
#include <console/controller.h>

extern int32_t voltage;

M_OBS_NODE_DEF(voltage_DrvFault)

U_ACTION_DEF(voltage_Sync)

U_ACTION_DEF(voltage_Enable)
U_ACTION_DEF(voltage_Disable)

U_ACTION_DEF(voltage_Start)
U_ACTION_DEF(voltage_Stop)
U_ACTION_DEF(voltage_Calib)

U_INTEGER_DEF(voltage_Voltage)


void Test_Voltage_Init(void);

#endif /* HIGH_SPEED_SHUTTER_TEST_VOLTAGE_VOLTAGE_H_ */
