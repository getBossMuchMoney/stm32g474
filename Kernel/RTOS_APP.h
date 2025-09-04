/******************************************************************************
 * Copyright(c), Wu xi xinqi power new energy technology co.,ltd
 * File Name: RTOS_APP.h
 * Description: The common used RTOS macro call by Application layer
 * Author:	Xue Chao
 * Version: 00
 * Date:
 * ***************************************************************************/
#ifndef _RTOS_APP_H_
#define _RTOS_APP_H_

#include "RTOS_Define.h"

extern TASK_STRUCT Task_Struct_Table[cMaxTask];

extern void sRTOSTimerTicker(void);
extern void sRTOSEventSend(UINT16 uwTaskPrio,UINT16 uwEventId);
extern void sRTOSEventSendIsr(UINT16 uwTaskPrio,UINT16 uwEventId);
extern void sRTOSEventMask(UINT16 uwTaskPrio,UINT16 uwEventId);
extern UINT16 suwRTOSGetEvent(UINT16 uwTaskPrio);

extern void   sRTOSInit(void);
extern void   sRTOSTaskCreate(void (*pTask)(),UINT16 uwPrio, UINT16 uwPeriod, UINT16 uwCnt);
extern void   sRTOSTaskStart(void);
extern UINT16 sRTOSFindHighPrioRdyTask(void);
extern void   sRTOSTaskDefault(void);
extern void   sRTOSPendTask(UINT16 uwPrio);
extern void   sRTOSRdyTask(UINT16 uwPrio);

#define  OSEventConfirm(event,EventID) (event & ((UINT16)1 << EventID))

#endif /*RTOS_APP_H_*/



















