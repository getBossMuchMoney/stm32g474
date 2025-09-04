/******************************************************************************
 * Copyright(c), Wu xi xinqi power new energy technology co.,ltd
 * File Name: RTOS_TIMER.C
 * Description: The timer ticker function
 * Author:	Xue Chao
 * Version: 00
 * Date:
 * ***************************************************************************/
#include "RTOS_Define.h"

extern TASK_STRUCT Task_Struct_Table[cMaxTask];
void sRTOSTimerTicker(void);
extern void sRTOSEventSendIsr(UINT16 uwTaskPrio,UINT16 uwEventId);

/******************************************************************************
 * Function Name: sRTOSTimerTicker
 * Description: Generate the timer event for each task.
 * Input: none
 * Output:none
 * Return: The highest priority of the task
 * ***************************************************************************/
void sRTOSTimerTicker(void)
{
	UINT16  i;
	
	for(i=0;i<cMaxTask;i++)
	{
		if(Task_Struct_Table[i].uwTaskTimerPeriod != 0)
		{
			if((Task_Struct_Table[i].uwTaskTimerCnt++) \
					>= (Task_Struct_Table[i].uwTaskTimerPeriod))
			{
				Task_Struct_Table[i].uwTaskTimerCnt = 0;
				sRTOSEventSendIsr(i,eTimerEventId);
			}
		}
		
	}
}



