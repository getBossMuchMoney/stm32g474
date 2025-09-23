/*******************************************************************************
 * File Name: app.h
 * Description: The system setting and the system macros definition
 * Designer: Miller Xue
 * Version: 00
 * Copyright: Liyuan Haina Co.Ltd
 *******************************************************************************/
#ifndef _APP_H
#define _APP_H

#include "stdint.h"
#include "stm32g4xx_ll_gpio.h"
#include "stm32g4xx_ll_usart.h"
#include "stm32g4xx_ll_tim.h"

#define EINT      	{__enable_irq();}
#define DINT      	{__disable_irq();}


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
#define    cPrioTest                      6
#define    cPrioEEprom                    10

extern void sMcuInitial(void);
void TIM2_IRQ(void);
void USART1_IRQ(void);
void USART2_IRQ(void);
#endif


