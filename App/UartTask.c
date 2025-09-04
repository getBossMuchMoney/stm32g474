/*******************************************************************************
 * File Name: UartTask.c
 * Description: The system status machine.
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#include "UartTask.h"
#include "App.h"
#include "ModbusRtu.h"
#include "RTOS_APP.h"
#include "RTOS_Define.h"
#include "string.h"
#include "UartDebug.h"


uint8_t ReadDatabuff[300] = {0};
uint8_t sci_buff[300] = {0};

ModbusOpt Opt = {
    .pWriteData = NULL,
    .pReadData = ReadDatabuff,
    .mod = SCIA,
    .station = 0,
    .addr = 0,
    .addr1 = 0,
    .func_code = 0,
    .err_code = 0,
    .reg_num = 0,
    .reg_num = 0
};

static uint8_t check_REG_Read(ModbusOpt *pOpt);
static uint8_t check_REG_Write(ModbusOpt *pOpt);
void processWriteREG(uint16_t addr, uint16_t reg_num);


static uint8_t check_REG_Read(ModbusOpt *pOpt)
{
    uint16_t addr_base = pOpt->addr & 0x80;

    if((addr_base == 0x00) || (addr_base == 0x80))
    {
            if (addr_base == 0x100)
            {
                if ((pOpt->addr & 0xFF) > (addr_base + MOD_STA_SIZE - 1))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_ADDR;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
                else if (((pOpt->addr & 0xFF) + pOpt->reg_num) > (addr_base + MOD_STA_SIZE))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_REG_NUM;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
                //sRTOSEventSendIsr(cPrioUpdateData, cUpdateDataTaskUpdateEvt);
            }
            else
            {
                if ((pOpt->addr & 0xFF) > (addr_base + MOD_SET_SIZE - 1))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_ADDR;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
                else if (((pOpt->addr & 0xFF) + pOpt->reg_num) > (addr_base + MOD_SET_SIZE))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_REG_NUM;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
            }

            read_REG(pOpt->addr, pOpt->reg_num, pOpt->pReadData);
            pOpt->err_code = MBEC_SUCSSES;
            if(pOpt->station != 0)
            {
                Modbus_Slaver_Respond(pOpt);
            }
            return 1;
    }
    else
    {
        pOpt->func_code += 0x80;
        pOpt->err_code = MBEC_ERR_ADDR;
        if(pOpt->station != 0)
        {
            Modbus_Slaver_Respond(pOpt);
        }
        return 0;
    }

}


static uint8_t check_REG_Write(ModbusOpt *pOpt)
{
    uint16_t addr = 0,addr_base = 0,reg_num = 0;
    if(pOpt->func_code == WRITE_AND_READ)
    {
        addr = pOpt->addr1;
        reg_num = pOpt->reg_num1;
    }
    else
    {
        addr = pOpt->addr;
        reg_num = pOpt->reg_num;
    }

    addr_base = addr & 0x80;

            if (addr_base == 0x80)
            {
                if ((addr & 0X80) > (addr_base + MOD_SET_SIZE - 1))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_ADDR;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
                else if (((addr & 0X80) + reg_num) > (addr_base + MOD_SET_SIZE))
                {
                    pOpt->func_code += 0x80;
                    pOpt->err_code = MBEC_ERR_REG_NUM;
                    if(pOpt->station != 0)
                    {
                        Modbus_Slaver_Respond(pOpt);
                    }
                    return 0;
                }
                else
                {
                        if (write_REG(addr, reg_num, pOpt->pWriteData) == MBEC_ERR_VALUE)
                        {
                            pOpt->func_code += 0x80;
                            pOpt->err_code = MBEC_ERR_VALUE;
                            if(pOpt->station != 0)
                            {
                                Modbus_Slaver_Respond(pOpt);
                            }
                            return 0;
                        }
                        read_REG(addr, reg_num, pOpt->pReadData);


                    if (pOpt->func_code != WRITE_AND_READ)
                    {
                        pOpt->err_code = MBEC_SUCSSES;
                        if(pOpt->station != 0)
                        {
                            Modbus_Slaver_Respond(pOpt);
                        }
                    }

                    return 1;
                }
            }
            else
            {
                 pOpt->func_code += 0x80;
                 pOpt->err_code = MBEC_ERR_ADDR;
                 if(pOpt->station != 0)
                 {
                     Modbus_Slaver_Respond(pOpt);
                 }
                 return 0;
            }

}


void sSciTask(void)
{
    uint16_t event, crc16, addr,sci_size = 0;
    ModbusOpt *pOpt = &Opt;

    event = suwRTOSGetEvent(cPrioUart);   // Get the current task event

    if (event & ((uint16_t)1 << cUartTaskSciaEvt))
    {
        pOpt->mod = SCIA;
        get_scidata(pOpt->mod, sci_buff, &sci_size);

        if (sci_size < 4)
        {
            memset(sci_buff,0,sci_size);
            return;
        }

        crc16 = CRC16(sci_buff, sci_size - 2);
        addr = sci_buff[2] << 8 | sci_buff[3];


        if (((crc16 & 0x00FF) == sci_buff[sci_size - 2]) && ((crc16 >> 8) == sci_buff[sci_size - 1]))
        {
            pOpt->station = sci_buff[0];

            if (((pOpt->station == 1) && ((addr >> 8) != can_opt.device_id)) || (pOpt->station > 1))
            {
                return;
            }

            if(pOpt->station == 0)
            {
               pOpt->addr = addr&0xFF;
            }
            else
            {
                pOpt->addr = addr;
            }


            pOpt->func_code = sci_buff[1];


            switch (pOpt->func_code)
            {
            case READ_REG:
            {
                pOpt->reg_num = sci_buff[4] >> 8 | sci_buff[5];
                check_REG_Read(pOpt);
            }
            break;

            case WRITE_SINGLE:
            {
                pOpt->reg_num = 1;
                pOpt->pWriteData = sci_buff + 4;
                check_REG_Write(pOpt);
            }
            break;

            case WIRITE_MULTI:
            {
                pOpt->reg_num = sci_buff[4] >> 8 | sci_buff[5];
                pOpt->pWriteData = sci_buff + 7;
                check_REG_Write(pOpt);
            }
            break;

            case WRITE_AND_READ:
            {
                pOpt->reg_num = sci_buff[4] >> 8 | sci_buff[5];
                pOpt->addr1 = sci_buff[6] << 8 | sci_buff[7];
                pOpt->reg_num1 = sci_buff[8] << 8 | sci_buff[9];
                pOpt->pWriteData = sci_buff + 11;

                if (check_REG_Write(pOpt))
                {
                    check_REG_Read(pOpt);
                }
            }
            break;

            default:
            {
                //
                pOpt->func_code += 0x80;
                pOpt->err_code = MBEC_ERR_CMD;
                if((pOpt->station != 0) && ((addr >> 8) == can_opt.device_id))
                {
                    Modbus_Slaver_Respond(pOpt);
                }
            }
            break;
            }
        }
        else
        {
            if((sci_buff[0] == 'Q') && (sci_buff[1] == '3') && (sci_buff[sci_size - 1] == 0x0D))
            {
#if !cDebugUartEn
#if cDataBufEn
                sUartQ3Com(sci_buff);
#endif
#endif
            }
            else if((sci_buff[0] == 's') && (sci_buff[1] == 't') && (sci_buff[2] == 'o') && (sci_buff[3] == 'p'))
            {
                sRTOSEventSend(cPrioDataProc, cBootEvt);
            }
            else
            {

            }
        }
        memset(sci_buff,0,sci_size);
    }

    if (event & ((uint16_t)1 << cUartTaskScibEvt))
    {}

    if (event & ((uint16_t)1 << cUartTaskScicEvt))
    {}

    if (event & ((uint16_t)1 << cUartTaskTimerEvt))
    {
#if !cDebugUartEn
#if cDataBufEn
        if(Gui_wLogStatus == 2)
        {
           UartSendWaveData();
           Gui_wLogStatus = 0;
        }
#endif
#endif
    }
}


