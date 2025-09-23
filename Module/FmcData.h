#ifndef _FMCDATA_H
#define _FMCDATA_H

#include "App.h"
#include "stdint.h"
#define Sram_BaseAddr  0x60000000

//only read
#define Ad_Sta_8                  (Sram_BaseAddr + (0x5a10<<1))
#define Ad_MicroArcCnt_8          (Sram_BaseAddr + (0x5a20<<1))
#define Ad_HardArcCnt_8           (Sram_BaseAddr + (0x5a40<<1))
#define	Ad_CurrAdValueH_8         (Sram_BaseAddr + (0x5510<<1))
#define	Ad_CurrAdValueL_8         (Sram_BaseAddr + (0x5540<<1))
#define	Ad_VoltAdValueH_8         (Sram_BaseAddr + (0x5560<<1))
#define	Ad_VoltAdValueL_8         (Sram_BaseAddr + (0x5580<<1))

//write and read
#define Ad_VoltSet_16      				(Sram_BaseAddr + (0xa510<<1))
#define Ad_CurrSet_16      				(Sram_BaseAddr + (0xa520<<1))
#define Ad_PowerSetH_16     			(Sram_BaseAddr + (0xa540<<1))
#define Ad_PowerSetL_16     			(Sram_BaseAddr + (0xa550<<1))
#define Ad_WorkMode_8      				(Sram_BaseAddr + (0xa560<<1))
#define Ad_CmdWord_8      				(Sram_BaseAddr + (0xa580<<1))
#define Ad_MicroArcDu_16   				(Sram_BaseAddr + (0xa5a0<<1))
#define	Ad_MicroArcPauseTime_16   (Sram_BaseAddr + (0xa5c0<<1))
#define	Ad_HardArcIm_16           (Sram_BaseAddr + (0xa5e0<<1))
#define	Ad_HardArcPauseTime_16    (Sram_BaseAddr + (0xa55e<<1))
#define	Ad_HardArcIx_16           (Sram_BaseAddr + (0xa55c<<1)) 
#define	Ad_HardArcUx_16           (Sram_BaseAddr + (0xa55a<<1))




void Fmc_WriteData_16bit(uint32_t addr,uint16_t Set_Value);
void Fmc_WriteData_8bit(uint32_t addr,uint8_t Set_Value);
uint16_t Fmc_ReadData_16bit(uint32_t addr);
uint8_t  Fmc_ReadData_8bit(uint32_t addr);

#endif
