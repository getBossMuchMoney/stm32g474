#ifndef _DATAPROCTASK_H
#define _DATAPROCTASK_H

#include "App.h"

#define    eDataProcTimerEvt             0

void sDataProcTask(void);
void sUpdateStatus(void);
void sExtCtrlCmdProc(void);
void sExtCtrlSettingProc(void);
void CalArc(void);
#endif
