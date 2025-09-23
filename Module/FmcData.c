#include "FmcData.h"


void Fmc_WriteData_16bit(uint32_t addr,uint16_t Set_Value)
{
	*(__IO uint16_t *)(addr) = Set_Value;
}

void Fmc_WriteData_8bit(uint32_t addr,uint8_t Set_Value)
{
	*(__IO uint8_t *)(addr) = Set_Value;
}


uint16_t Fmc_ReadData_16bit(uint32_t addr)
{
   return (((*(__IO uint8_t *)(addr | 0x02))<<8) | (*(__IO uint8_t *)(addr)));
}

uint8_t  Fmc_ReadData_8bit(uint32_t addr)
{
	return (*(__IO uint8_t *)(addr));
}
