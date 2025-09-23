#include "DataProcTask.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "ModbusRtu.h"
#include "FmcData.h"

#define MAX_CURR_VALUE  100
#define MAX_VOLT_VALUE  1500
#define MAX_ADVALUE     32767

uint8_t Fpga_State = 0;
uint8_t CalRateCycleCnt = 0;
uint32_t u32_MicroArcCnt = 0,u32_HardArcCnt = 0;
uint16_t u16_MicroArcRate = 0,u16_HardArcRate = 0;

void CalArc(void)
{
	 uint8_t MicroArcCnt = Fmc_ReadData_8bit(Ad_MicroArcCnt_8);
   uint8_t HardArcCnt = Fmc_ReadData_8bit(Ad_HardArcCnt_8);
	 Fpga_State = Fmc_ReadData_8bit(Ad_Sta_8);	 
	 if((Fpga_State & 0x01) == 1)
	 {
		 CalRateCycleCnt++;
		 u16_MicroArcRate += MicroArcCnt;
	   u16_HardArcRate += HardArcCnt;
		 	 	 
		 if(CalRateCycleCnt >= 200)
		 {
		   CalRateCycleCnt = 0;
		   u16_MicroArcRate *= 5;
		   u16_HardArcRate *= 5;
		   uModSta.REG.u16_MicroArcRate = u16_MicroArcRate;
		   uModSta.REG.u16_HardArcRate = u16_HardArcRate;
		   u16_MicroArcRate = 0;
		   u16_HardArcRate = 0;
	   }
		 
		 u32_MicroArcCnt += MicroArcCnt;
		 u32_HardArcCnt += HardArcCnt;	
		 
		 if(u32_MicroArcCnt >= 65535)
		 {
			 uModSta.REG.u16_MicroArcCnt = 65535;
			 u32_MicroArcCnt = 65535;
		 }
		 else
		 {			 
			 uModSta.REG.u16_MicroArcCnt = 	u32_MicroArcCnt; 
		 }
		 
		 if(u32_HardArcCnt >= 65535)
		 {
			 uModSta.REG.u16_HardArcCnt = 65535;
			 u32_HardArcCnt = 65535;
		 }
		 else
		 {			 
			 uModSta.REG.u16_HardArcCnt = u32_HardArcCnt;		 
		 }
		 
	 }
	 else
	 {
		 CalRateCycleCnt = 0;
		 uModSta.REG.u16_MicroArcCnt = 0;
     uModSta.REG.u16_HardArcCnt = 0; 
     uModSta.REG.u16_MicroArcRate = 0;
		 uModSta.REG.u16_HardArcRate = 0;
	 }

}

void sDataProcTask(void)
{
    uint16_t event;

    event = suwRTOSGetEvent(cPrioDataProc); // Get the current task event

    if (event & ((uint16_t)1 << eDataProcTimerEvt))
    {
        sUpdateStatus();
			  sExtCtrlCmdProc();
			  sExtCtrlSettingProc();
    }

}



void sUpdateStatus(void)
{
	uint16_t CurrAd,VoltAd = 0;	
	float Curr = 0,Volt = 0;
	
	CurrAd = (((uint16_t)Fmc_ReadData_8bit(Ad_CurrAdValueH_8))<<8) | ((uint16_t)Fmc_ReadData_8bit(Ad_CurrAdValueL_8));
	VoltAd = (((uint16_t)Fmc_ReadData_8bit(Ad_VoltAdValueH_8))<<8) | ((uint16_t)Fmc_ReadData_8bit(Ad_VoltAdValueL_8));
	
	Curr = ((float)CurrAd) / MAX_ADVALUE * MAX_CURR_VALUE;
	Volt = ((float)VoltAd) / MAX_ADVALUE * MAX_VOLT_VALUE;
	
	uModSta.REG.u16_IoutAct = Curr * 100;
	uModSta.REG.u16_VoutAct = Volt * 10;
		
}


void sExtCtrlCmdProc(void)
{
	if(uModSet.REG.U16_CmdWd.BIT.u16_TurnOnOff == 1)
	{
		Fmc_WriteData_8bit(Ad_CmdWord_8,1);
	}
	else
	{
		Fmc_WriteData_8bit(Ad_CmdWord_8,0);
	}		
}


void sExtCtrlSettingProc(void)
{
	float CurrValue = 0,VoltValue = 0;
	uint32_t PowerValue = 0;
	CurrValue = ((float)uModSet.REG.u16_MaxIout)/100/MAX_CURR_VALUE*MAX_ADVALUE;
	VoltValue = ((float)uModSet.REG.u16_MaxVout)/10/MAX_VOLT_VALUE*MAX_ADVALUE;
	PowerValue = CurrValue * VoltValue;
	
	Fmc_WriteData_16bit(Ad_VoltSet_16,VoltValue);
	Fmc_WriteData_16bit(Ad_CurrSet_16,CurrValue);
	Fmc_WriteData_16bit(Ad_PowerSetH_16,PowerValue>>16);
	Fmc_WriteData_16bit(Ad_PowerSetL_16,PowerValue&0xFFFF);
	Fmc_WriteData_8bit(Ad_WorkMode_8,uModSet.REG.u16_OutputMode);
	Fmc_WriteData_16bit(Ad_MicroArcDu_16,uModSet.REG.u16_MicroArcDu);
	Fmc_WriteData_16bit(Ad_MicroArcPauseTime_16,uModSet.REG.u16_MicroArcPauseTime);
	Fmc_WriteData_16bit(Ad_HardArcIm_16,uModSet.REG.u16_HardArcIm);
	Fmc_WriteData_16bit(Ad_HardArcPauseTime_16,uModSet.REG.u16_HardArcPauseTime);
	Fmc_WriteData_16bit(Ad_HardArcIx_16,uModSet.REG.u16_HardArcIx);
	Fmc_WriteData_16bit(Ad_HardArcUx_16,uModSet.REG.u16_HardArcUx);	
}

