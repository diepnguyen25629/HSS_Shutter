#ifndef HIGH_SPEED_SHUTTER_ANALOG_HALL_ANALOG_HALL_H_
#define HIGH_SPEED_SHUTTER_ANALOG_HALL_ANALOG_HALL_H_

#include <core/engine.h>

typedef struct AnalogHallData
{
	int16_t hA;
	int16_t hB;
	int16_t hC;
}a_hall_data_t;

typedef struct AnalogHall
{
	a_hall_data_t raw;
	a_hall_data_t rawFilter;
	a_hall_data_t norm;
	a_hall_data_t offset;
	a_hall_data_t amplitude;
} a_hall_t;

extern a_hall_t analogHall;

void AnalogHall_Init(void);

#endif /* HIGH_SPEED_SHUTTER_ANALOG_HALL_ANALOG_HALL_H_ */
