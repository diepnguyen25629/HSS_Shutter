#include "analog-hall.h"
#include "dma.h"
#include "adc.h"
#include <console/log.h>

#define HALL_FILTER_SHIFT	2

a_hall_t analogHall = {};
static int32_t hA_Filter = 0;
static int32_t hB_Filter = 0;
static int32_t hC_Filter = 0;

void AnalogHall_Init(void)
{
	/* Set DMA transfer addresses of source and destination */
	LL_DMA_ConfigAddresses(DMA1,
	LL_DMA_CHANNEL_1, LL_ADC_DMA_GetRegAddr(ADC3, LL_ADC_DMA_REG_REGULAR_DATA),
			(uint32_t) (&analogHall.raw.hB),	// A
			LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
	/* Set DMA transfer addresses of source and destination */
	LL_DMA_ConfigAddresses(DMA1,
	LL_DMA_CHANNEL_2, LL_ADC_DMA_GetRegAddr(ADC4, LL_ADC_DMA_REG_REGULAR_DATA),
			(uint32_t) (&analogHall.raw.hC),	// B
			LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
	/* Set DMA transfer addresses of source and destination */
	LL_DMA_ConfigAddresses(DMA1,
	LL_DMA_CHANNEL_3, LL_ADC_DMA_GetRegAddr(ADC5, LL_ADC_DMA_REG_REGULAR_DATA),
			(uint32_t) (&analogHall.raw.hA),	// C
			LL_DMA_DIRECTION_PERIPH_TO_MEMORY);

	/* Set DMA transfer size */
	LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_1, 1);
	LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_2, 1);
	LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_3, 1);

	/* Enable DMA transfer interruption: transfer complete */
	LL_DMA_EnableIT_TC(DMA1, LL_DMA_CHANNEL_1);
	/* Enable DMA transfer interruption: transfer error */
	LL_DMA_EnableIT_TE(DMA1, LL_DMA_CHANNEL_1);
	LL_DMA_EnableIT_TE(DMA1, LL_DMA_CHANNEL_2);
	LL_DMA_EnableIT_TE(DMA1, LL_DMA_CHANNEL_3);

	/*## Activation of DMA #####################################################*/
	/* Enable the DMA transfer */
	LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_1);
	LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_2);
	LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);

//	analogHall.amplitude.hA = 1330; // hA_Amplitude
//	analogHall.amplitude.hB = 1341; // hB_Amplitude
//	analogHall.amplitude.hC = 1394; // hC_Amplitude
//
//	analogHall.offset.hA = 2623; // hA_Offset
//	analogHall.offset.hB = 2618; // hB_Offset
//	analogHall.offset.hC = 2600; // hC_Offset

	analogHall.amplitude.hA = 1286; // hA_Amplitude
	analogHall.amplitude.hB = 1308; // hB_Amplitude
	analogHall.amplitude.hC = 1199; // hC_Amplitude

	analogHall.offset.hA = 2553; // hA_Offset
	analogHall.offset.hB = 2520; // hB_Offset
	analogHall.offset.hC = 2541; // hC_Offset
}

void DMA1_Channel1_IRQHandler(void)
{
	if (LL_DMA_IsActiveFlag_TC1(DMA1))
	{
		LL_DMA_ClearFlag_TC1(DMA1);
		LL_ADC_INJ_StartConversion(ADC1);
		LL_ADC_INJ_StartConversion(ADC2);
		hA_Filter = hA_Filter - (hA_Filter >> HALL_FILTER_SHIFT) + analogHall.raw.hA;
		hB_Filter = hB_Filter - (hB_Filter >> HALL_FILTER_SHIFT) + analogHall.raw.hB;
		hC_Filter = hC_Filter - (hC_Filter >> HALL_FILTER_SHIFT) + analogHall.raw.hC;

		analogHall.rawFilter.hA = hA_Filter >> HALL_FILTER_SHIFT;
		analogHall.rawFilter.hB = hB_Filter >> HALL_FILTER_SHIFT;
		analogHall.rawFilter.hC = hC_Filter >> HALL_FILTER_SHIFT;
	}
	if (LL_DMA_IsActiveFlag_TE1(DMA1))
	{
		LL_DMA_ClearFlag_TE1(DMA1);
		LOG_PRINT("DMA1-TE1");
		//TODO:
	}
}

void DMA1_Channel2_IRQHandler(void)
{
	if (LL_DMA_IsActiveFlag_TE2(DMA1))
	{
		LL_DMA_ClearFlag_TE2(DMA1);
		LOG_PRINT("DMA1-TE2");
		//TODO:
	}
}

void DMA1_Channel3_IRQHandler(void)
{
	if (LL_DMA_IsActiveFlag_TE3(DMA1))
	{
		LL_DMA_ClearFlag_TE3(DMA1);
		LOG_PRINT("DMA1-TE3");
		//TODO:
	}
}
