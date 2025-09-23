/*
 * ModbusRtu.h
 *
 *  Created on: 2024��12��17��
 *      Author: dell
 */

#ifndef MODULE_MODBUSRTU_H_
#define MODULE_MODBUSRTU_H_

#include "stdlib.h"
#include "UartFunction.h"

#define MOD_STA_SIZE (sizeof(MOD_STA)>>1)
#define MOD_SET_SIZE (sizeof(MOD_SET)>>1)

typedef enum
{
    MBEC_SUCSSES = 0,
    MBEC_ERR_CMD = 1,
    MBEC_ERR_ADDR = 2,
    MBEC_ERR_VALUE = 3,
    MBEC_ERR_FIALD = 4,
    MBEC_ERR_PWD = 5,
    MBEC_ERR_FRAME = 6,
    MBEC_READ_ONLY = 7,
    MBEC_RUN_EDIT = 8,
    MBEC_PWD_PROTECT = 9,
    MBEC_ERR_REG_NUM = 0xA,
    MBEC_NO_AUTHORITY = 0xB,
} MDB_ErrCode;

typedef enum
{
    READ_REG = 0x03,
    WRITE_SINGLE = 0x06,
    WIRITE_MULTI = 0x10,
    WRITE_AND_READ = 0x17,
} MODB_FUNCC;


typedef enum
{
    MAXIOUT = 0,
    MAXVOUT,
    MAXPOUT,
    OUTPUT_MODE,
    SLOPE_ICC,
    SLOPE_VCV,
    SLOPE_PCP,
    POWER_ONOFF,
    PFC_OPENLOOP_EN,
    DC_OPENLOOP_EN,
    CAL_EN,
    RUN_CAL,
    REF_VBUS,
    FREQ_MODE,
    OVERLOAD_COEFFI,
    OVERLOAD_TIME,
    CLEAR_ERR,
    DATA_SAVE,
    IAP_EN,
    DUTY_PFCOP = 0x34,
    DUTY_DCDCOP = 0x35,
    PLL_KP = 0x48,
    PLL_KI = 0x4A,
    PFC_A0 = 0x4C,
    PFC_A1 = 0x4E,
    PFC_B0 = 0x50,
    PFC_B1 = 0x52,
    PFC_B2 = 0x54,
    PFC_KD = 0x56,
    PFC_KZ = 0x58,
    PFC_KP = 0x5A,
    PFC_KI = 0x5C,
    DC_CL_KP = 0x5E,
    DC_CL_KI = 0x60,
    DC_SC_KP = 0x62,
    DC_SC_KI = 0x64,
    DC_UL_KP = 0x66,
    DC_UL_KI = 0x68,

}MODSETTING;

typedef union
{
    uint16_t buf[2];
    uint32_t value;
} U_u32;

typedef union
{
    uint16_t buf[2];
    int32_t  value;
} U_i32;

typedef union
{
    uint16_t buf[2];
    uint32_t value;
    struct {
        uint32_t HardwareFault:1;
        uint32_t SoftStartFail:1;
        uint32_t GridVoltHigh:1;
        uint32_t GridVoltLow:1;
        uint32_t PowerFail:1;
        uint32_t GridFreqLow:1;
        uint32_t GridFreqHigh:1;
        uint32_t IpCurrOCP:1;
        uint32_t OpCurrOCP:1;
        uint32_t CTCurrOCP:1;
        uint32_t OpVoltOVP:1;
        uint32_t BusOVP:1;
        uint32_t BusUVP:1;
        uint32_t OverTemp1:1;
        uint32_t OverTemp2:1;
        uint32_t OverTemp3:1;
        uint32_t OverTemp4:1;
        uint32_t FanFault:1;
        uint32_t GridVoltUnblc:1;
        uint32_t GridCurrOver:1;
        uint32_t OutputCurrOver:1;
        uint32_t OverLoad:1;
        uint32_t BusShort:1;
        uint32_t SwErr:1;
        uint32_t Resv:7;
        uint32_t Errflag:1;
    }BIT;
}U_ModErrcode;




typedef struct
{
    uint8_t *pReadData;
    uint8_t *pWriteData;
    SCI_MODE mod;
    uint16_t station;
    uint16_t addr;
    uint16_t addr1;
    uint16_t func_code;
    uint16_t err_code;
    uint16_t reg_num;
    uint16_t reg_num1;

}ModbusOpt;


typedef union
{
    uint16_t value;
    struct {
        uint16_t u16_TurnOnOff:1;
        uint16_t u16_Resv1:1;
        uint16_t u16_ClearErr:1;
        uint16_t u16_IapEN:1;
        uint16_t u16_PfcOpenLoopEN:1;
        uint16_t u16_DcOpenLoopEN:1;
        uint16_t u16_DataSave:1;
        uint16_t u16_ResetCtrlPara:1;
        uint16_t u16_Resv7:8;
    }BIT;
}U_ModCMD;


typedef struct
{
    uint16_t u16_Vab;
    uint16_t u16_Vbc;
    uint16_t u16_Vca;
    uint16_t u16_Ia;
    uint16_t u16_Ib;
    uint16_t u16_Ic;
    uint16_t u16_Iai1;
    uint16_t u16_Ibi1;
    uint16_t u16_Ici1;
    uint16_t u16_Iai2;
    uint16_t u16_Ibi2;
    uint16_t u16_Ici2;
    uint16_t u16_Vbus;
    uint16_t u16_Resv13[2];
    uint16_t  u16_Iout1;
    uint16_t  u16_Vout2;
    uint16_t u16_Freq;
    uint16_t  u16_Idcout;
    uint16_t u16_Vout;
    uint16_t u16_Pin;
    uint16_t u16_Pinact;
    uint16_t u16_Pout;
    int16_t  i16_Temp1;
    int16_t  i16_Temp2;
    int16_t  i16_Temp3;
    int16_t  i16_Temp4;
    uint16_t u16_Addr;
    uint16_t u16_WorkMode;
    uint16_t u16_State;

    U_ModErrcode u32_ErrCode;
    U_u32 u32_Version;
    uint16_t u16_MicroArcCnt;
		uint16_t u16_MicroArcRate;
		uint16_t u16_HardArcCnt;
		uint16_t u16_HardArcRate;
		uint16_t u16_IoutAct;
		uint16_t u16_VoutAct;

} MOD_STA;


typedef struct
{
    uint16_t u16_MaxIout;
    uint16_t u16_MaxVout;
    uint16_t u16_MaxPout;
    uint16_t u16_OutputMode;
    uint16_t u16_SlopeIcc;
    uint16_t u16_SlopeVcv;
    uint16_t u16_SlopePcp;
    U_ModCMD U16_CmdWd;
    uint16_t u16_ModuleEn;
    uint16_t u16_EnCalType;
    uint16_t u16_RunCal;
    uint16_t u16_RefVbus;
    uint16_t u16_FreqMode;
    uint16_t u16_OverloadCoeffi;
    uint16_t u16_OverloadTime;
    uint16_t u16_DutyPfcOpenLoop;
    uint16_t u16_FreqLlcOpenLoop;

    uint16_t u16_RefValCCal1;
    uint16_t u16_ActValCCal1;
    uint16_t u16_RefValCCal2;
    uint16_t u16_ActValCCal2;
    uint16_t u16_RefValCCal3;
    uint16_t u16_ActValCCal3;
    uint16_t u16_RefValCCal4;
    uint16_t u16_ActValCCal4;
    uint16_t u16_RefValCCal5;
    uint16_t u16_ActValCCal5;
    uint16_t u16_RefValCCal6;
    uint16_t u16_ActValCCal6;
    uint16_t u16_RefValCCal7;
    uint16_t u16_ActValCCal7;
    uint16_t u16_RefValCCal8;
    uint16_t u16_ActValCCal8;

    uint16_t u16_RefValUCal1;
    uint16_t u16_ActValUCal1;
    uint16_t u16_RefValUCal2;
    uint16_t u16_ActValUCal2;
    uint16_t u16_RefValUCal3;
    uint16_t u16_ActValUCal3;
    uint16_t u16_RefValUCal4;
    uint16_t u16_ActValUCal4;
    uint16_t u16_RefValUCal5;
    uint16_t u16_ActValUCal5;
    uint16_t u16_RefValUCal6;
    uint16_t u16_ActValUCal6;
    uint16_t u16_RefValUCal7;
    uint16_t u16_ActValUCal7;
    uint16_t u16_RefValUCal8;
    uint16_t u16_ActValUCal8;

    uint16_t u16_Resv[3];

    U_i32 i32_CtrlK1;
    U_i32 i32_CtrlK2;
    U_i32 i32_CtrlK3;
    U_i32 i32_CtrlK4;
    U_i32 i32_CtrlK5;
    U_i32 i32_CtrlK6;
    U_i32 i32_CtrlK7;
    U_i32 i32_CtrlK8;
    U_i32 i32_CtrlK9;
    U_i32 i32_CtrlK10;
    U_i32 i32_CtrlK11;
    U_i32 i32_CtrlK12;
    U_i32 i32_CtrlK13;
    U_i32 i32_CtrlK14;
    U_i32 i32_CtrlK15;
    U_i32 i32_CtrlK16;
    U_i32 i32_CtrlK17;
    U_i32 i32_CtrlK18;
    U_i32 i32_CtrlK19;
    U_i32 i32_CtrlK20;
		uint16_t u16_MicroArcDu;
		uint16_t u16_MicroArcPauseTime;
		uint16_t u16_HardArcIm;
		uint16_t u16_HardArcPauseTime;
		uint16_t u16_HardArcIx;
		uint16_t u16_HardArcUx;
} MOD_SET;



typedef union
{
    MOD_STA  REG;
    uint16_t buff[MOD_STA_SIZE];
} U_MOD_STA;


typedef union
{
    MOD_SET  REG;
    uint16_t buff[MOD_SET_SIZE];
} U_MOD_SET;

extern uint16_t device_addr;

extern U_MOD_STA uModSta;
extern U_MOD_SET uModSet;
extern uint8_t u8DeviceStationNum;
extern uint8_t UartTxbuff[SCI_NUM][300];

void Modbus_Slaver_Respond(ModbusOpt *pOpt);
void Modbus_Master_Ask(ModbusOpt *pOpt);

void Value64SaveInBuff(const uint64_t *pvalue, uint8_t *pdata);
void BuffSaveInValue64(uint8_t *pdata,uint64_t *pvalue);
void Value32SaveInBuff(const uint32_t *pvalue, uint8_t *pdata);
void BuffSaveInValue32(uint8_t *pdata,uint32_t *pvalue);
void Value16SaveInBuff(const uint16_t *pvalue, uint8_t *pdata);
void BuffSaveInValue16(uint8_t *pdata,uint16_t *pvalue);
void read_REG(uint16_t addr, uint16_t reg_num, uint8_t *pdata);
void sModbusInit(void);

MDB_ErrCode write_REG(uint16_t addr, uint16_t reg_num, uint8_t *pdata);

uint16_t CRC16(uint8_t * puchMsg,uint16_t usDataLen);


#endif /* MODULE_MODBUSRTU_H_ */
