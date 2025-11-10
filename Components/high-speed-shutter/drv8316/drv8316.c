#include "define.h"
#include "drv8316.h"
#include "spi.h"

M_OBS_SUBJECT(Drv8316_Complete)

static inline uint16_t calculate_parity(uint16_t data_word) {
    uint8_t num_ones = 0;

    while (data_word) {
        num_ones += (uint8_t)(data_word & 1U);
        data_word >>= 1;
    }

    uint16_t parity_bit = (num_ones % 2U == 0U) ? 0U : 1U;
    return parity_bit;
}

static inline void transfer_data(uint16_t data)
{
	CLEAR_SCS_DRV8316R;
	//write to Register
	LL_SPI_TransmitData16(DRV8316R_SPI_MODULE, data);
}

void Drv8316_Init()
{
	M_OBS_SUBJECT_INIT(Drv8316_CompleteSubject, sizeof(uint16_t));

	// Initialize SPI MODULE
	DRV8316R_SPI_MODULE_INIT;
	LL_SPI_EnableIT_RXNE(DRV8316R_SPI_MODULE);
//	LL_SPI_DisableIT_TXE(DRV8316R_SPI_MODULE);
	LL_SPI_Enable(DRV8316R_SPI_MODULE);
}

void Drv8316_Write_Command(uint8_t addr, uint8_t data)
{
	uint16_t data_ = DRV_WRITE|(addr << 9) | data;
	uint16_t parity = calculate_parity(data_);
	uint16_t data_transfer = data_|((parity<<8)&0x100);
	transfer_data(data_transfer);
}

void Drv8316_Read_Command(uint8_t addr)
{
	uint16_t data_ = DRV_READ|(addr << 9);
	uint16_t parity = calculate_parity(data_);
	uint16_t data_transfer = data_|((parity<<8)&0x100);
	transfer_data(data_transfer);
}


DRV8316R_ISR_HANDLER()
{
	if(LL_SPI_IsActiveFlag_RXNE(DRV8316R_SPI_MODULE))
	{
		SET_SCS_DRV8316R;
		uint16_t res = LL_SPI_ReceiveData16(DRV8316R_SPI_MODULE);
		Observer_Notify(&Drv8316_CompleteSubject, &res);
	}
}
