/******************************************************************************
 * Copyright(c), Wu xi xinqi power new energy technology co.,ltd
 * File Name: RTOS_EVENT.C
 * Description: The event functions
 * Author:	Xue Chao
 * Version: 00
 * Date:
 * ***************************************************************************/
#include "RTOS_Define.h"

extern TASK_STRUCT Task_Struct_Table[cMaxTask];
extern UINT16 uwTaskRdyList;
void sRTOSEventSend(UINT16 uwTaskPrio,UINT16 uwEventId);
void sRTOSEventSendIsr(UINT16 uwTaskPrio,UINT16 uwEventId);
void sRTOSEventMask(UINT16 uwTaskPrio,UINT16 uwEventId);
UINT16 suwRTOSGetEvent(UINT16 uwTaskPrio);



/******************************************************************************
 * Function Name: sRTOSEventSend
 * Description: Send the event to the corresponding task
 * Input: uwTaskPrio -- The task priority
 *  	  uwEventId -- The Event for the task
 * Output: None
 * Return: None
 * ***************************************************************************/
void sRTOSEventSend(UINT16 uwTaskPrio,UINT16 uwEventId)
{
 	mRTOS_INT_DISABLE();
 	if((((UINT16)0x1<<uwEventId) & (Task_Struct_Table[uwTaskPrio].uwTaskEventMask)) != 0)
 	{	
 		Task_Struct_Table[uwTaskPrio].uwTaskEvent |= ((UINT16)0x1<<uwEventId);
 		uwTaskRdyList |= ((UINT16)0x1<<uwTaskPrio);	
 	}
 	mRTOS_INT_ENABLE();
}

/******************************************************************************
 * Function Name: sRTOSEventSendIsr
 * Description: Send the event to the corresponding task in the ISR 
 * Input: uwTaskPrio -- The task priority
 *  	  uwEventId -- The Event for the task
 * Output: None
 * Return: None
 * ***************************************************************************/
void sRTOSEventSendIsr(UINT16 uwTaskPrio,UINT16 uwEventId)
{
	mRTOS_INT_DISABLE();
 	if((((UINT16)0x1<<uwEventId) & (Task_Struct_Table[uwTaskPrio].uwTaskEventMask)) != 0)
 	{	
		
 		Task_Struct_Table[uwTaskPrio].uwTaskEvent |= ((UINT16)0x1<<uwEventId);
 		uwTaskRdyList |= ((UINT16)0x1<<uwTaskPrio);	
		
 	}
	mRTOS_INT_ENABLE();
}

/******************************************************************************
 * Function Name: suwRTOSGetEvent
 * Description: Get the event of the certain task
 * Input: uwTaskPrio -- The task priority
 * Output: None
 * Return: The certain task event
 * ***************************************************************************/
UINT16 suwRTOSGetEvent(UINT16 uwTaskPrio)
{
	UINT16 uwEventTemp;
	
	mRTOS_INT_DISABLE();
	uwEventTemp = Task_Struct_Table[uwTaskPrio].uwTaskEvent;
	Task_Struct_Table[uwTaskPrio].uwTaskEvent &= 0x0000;
	mRTOS_INT_ENABLE();
	
	return(uwEventTemp);
}

/******************************************************************************
 * Function Name: sRTOSEventMask
 * Description: Mask the certain event when needed
 * Input: uwTaskPrio -- The task priority
 *  	  uwEventId -- The Event for the task
 * Output: None
 * Return: None
 * ***************************************************************************/
void sRTOSEventMask(UINT16 uwTaskPrio,UINT16 uwEventId)
{
	UINT16 uwMaskTemp;
	
	uwMaskTemp = Task_Struct_Table[uwTaskPrio].uwTaskEventMask;
	uwMaskTemp &= (~((UINT16)0x1<<uwEventId));
	
	mRTOS_INT_DISABLE();
	Task_Struct_Table[uwTaskPrio].uwTaskEventMask = uwMaskTemp;
	mRTOS_INT_ENABLE();
	
}


 
 
//
