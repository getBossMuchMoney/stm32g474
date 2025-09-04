/*******************************************************************************
 * File Name: app.h
 * Description: The system setting and the system macros definition
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#ifndef _APP_H
#define _APP_H

#define    cPWM_OpenLoop_Test   0
#define    cDCDroopEn           1
#define    cSW_VERSION          10000L

//Task priority definition
#define    cPrioSuper                     1
#define    cPrioProtect                   2
#define    cPrioMeasure                   3
#define    cPrioDebug                     4
#define    cPrioUart                      4
#define    cPrioDataProc                  5
#define    cPrioPara                      6
#define    cPrioEEprom                    10

extern void sMcuInitial(void);
#endif


