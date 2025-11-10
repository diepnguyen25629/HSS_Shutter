#ifndef DRV8316_DRV8316_H_
#define DRV8316_DRV8316_H_

#include <core/engine.h>
#include <core/machine.h>
#include <core/observer.h>

M_OBS_SUBJECT_DEF(Drv8316_Complete)

enum DRV_COMMAND
{
	DRV_NONE = 0,
	DRV_UNLOCK_REGS,
	DRV_LOCK_REGS,
	DRV_READ_CR1_REG,
	DRV_READ_CR2_REG,
	DRV_READ_CR3_REG,
	DRV_READ_CR4_REG,
	DRV_READ_CR5_REG,
	DRV_READ_CR6_REG,
	DRV_READ_CR10_REG,
	DRV_READ_IC_STT_REG,
	DRV_READ_STT_1_REG,
	DRV_READ_STT_2_REG,
	DRV_WRITE_CR1_REG,
	DRV_WRITE_CR2_REG,
	DRV_WRITE_CR3_REG,
	DRV_WRITE_CR4_REG,
	DRV_WRITE_CR5_REG,
	DRV_WRITE_CR6_REG,
	DRV_WRITE_CR10_REG,
};

void Drv8316_Init(void);
void Drv8316_Write_Command(uint8_t addr, uint8_t data);
void Drv8316_Read_Command(uint8_t addr);

#endif /* DRV8316_DRV8316_H_ */
