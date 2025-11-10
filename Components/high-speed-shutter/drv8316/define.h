#ifndef DRV8316_DEFINE_H_
#define DRV8316_DEFINE_H_

#define DRV8316R_SPI_MODULE			SPI1
#define DRV8316R_SPI_MODULE_INIT	MX_SPI1_Init()
#define DRV8316R_ISR_HANDLER()		void SPI1_IRQHandler(void)

#define CLEAR_SCS_DRV8316R    (GPIOB->BSRR |= GPIO_BSRR_BR6)	//FIXME
#define SET_SCS_DRV8316R     (GPIOB->BSRR |= GPIO_BSRR_BS6) 	//FIXME

#define DRV_WRITE 0x0000
#define DRV_READ  0x8000

#define DRV_PARITY_EVEN     	0x0000
#define DRV_PARITY_ODD      	0x0100

#define ADDR_IC_STATUS          0x00
#define ADDR_STATUS_REG_1		0x01
#define ADDR_STATUS_REG_2		0x02
#define ADDR_CONTROL_REG_1		0x03
#define ADDR_CONTROL_REG_2		0x04
#define ADDR_CONTROL_REG_3		0x05
#define ADDR_CONTROL_REG_4		0x06
#define ADDR_CONTROL_REG_5		0x07
#define ADDR_CONTROL_REG_6		0x08
#define ADDR_CONTROL_REG_10		0x0C

#define UNLOCK_REGS				0x03
#define LOCK_REGS				0x06

#define SLEW_25					(0x00)
#define SLEW_50					(0x01 << 3)
#define SLEW_125				(0x02 << 3)
#define SLEW_200				(0x03 << 3)

#define MODE_6_PWM				(0x00)
#define MODE_6_PWM_CUR_LIMIT	(0x01 << 1)
#define MODE_3_PWM				(0x02 << 1)
#define MODE_3_PWM_CUR_LIMIT	(0x03 << 1)

#define CLR_FLT					0x01

#define OVP_SEL_34				(0x00)
#define OVP_SEL_22				(0x01 << 3)
#define OVP_EN					(0x01 << 2)
#define OVP_DIS					(0x00)

#define OTW_REP_EN				(0x01)
#define OTW_REP_DIS				(0x00)

#define OCP_MODE_SHUTDOWN		(0x00)
#define OCP_MODE_AUTO_RETRY		(0x01)
#define OCP_MODE_REPORT_ONLY	(0x02)
#define OCP_MODE_NO_ACTION		(0x03)

#define OCP_LVL_16				(0x00)
#define OCP_LVL_24				(0x01 << 2)

#define OCP_DEG_0_20_US			(0x00 << 4)
#define OCP_DEG_0_60_US			(0x01 << 4)
#define OCP_DEG_1_25_US			(0x02 << 4)
#define OCP_DEG_1_60_US			(0x03 << 4)

#define CSA_GAIN_0_15			(0x00)
#define CSA_GAIN_0_30			(0x01)
#define CSA_GAIN_0_60			(0x02)
#define CSA_GAIN_1_20			(0x03)

#define EN_ASR					(0x01 << 2)
#define DIS_ASR					(0x00)
#define EN_AAR					(0x01 << 3)
#define DIS_AAR					(0x00)

#define BUCK_DIS				(0x01)
#define BUCK_EN					(0x00)

#define BUCK_SEL_3_3			(0x00)
#define BUCK_SEL_5_0			(0x01 << 1)
#define BUCK_SEL_4_0			(0x02 << 1)
#define BUCK_SEL_5_7			(0x03 << 1)

#define DLYCMP_EN				(0x01 << 4)
#define DLYCMP_DIS				(0x00)
#define DLY_TARGET_0_0_US		(0x00)
#define DLY_TARGET_0_4_US		(0x01)
#define DLY_TARGET_0_6_US		(0x02)
#define DLY_TARGET_0_8_US		(0x03)
#define DLY_TARGET_1_0_US		(0x04)
#define DLY_TARGET_1_2_US		(0x05)
#define DLY_TARGET_1_4_US		(0x06)
#define DLY_TARGET_1_6_US		(0x07)
#define DLY_TARGET_1_8_US		(0x08)
#define DLY_TARGET_2_0_US		(0x09)
#define DLY_TARGET_2_2_US		(0x0A)
#define DLY_TARGET_2_4_US		(0x0B)
#define DLY_TARGET_2_6_US		(0x0C)
#define DLY_TARGET_2_8_US		(0x0D)
#define DLY_TARGET_3_0_US		(0x0E)
#define DLY_TARGET_3_2_US		(0x0F)

#endif /* DRV8316_DEFINE_H_ */
