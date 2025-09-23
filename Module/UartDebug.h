/******************************************************************************
File name: UartDebug.h
Author: Miller
Version: V00
Date: 2020.4.9
Description: 	the head file for the UartDebug.c used for IPMOS debug
Notes:
Copyright:
******************************************************************************/
#ifndef _UARTDEBUG_H
#define _UARTDEBUG_H

#include "app.h"


#define     cDebugUartEn            0
#define     cDataBufEn              0

/*#if cDebugUartEn == 0
typedef    uint16_t   uint8_t;
#else
typedef    uint16_t   uint8_t;//typedef    unsigned char   uint8_t;
#endif*/

#define     cMeasureLength          27

//Costant define
#define     MAX_COMMAND_LENGTH      50
#define     cUserBufSize            150
#define     cEOI                    0x0D
#define		cConfigTimeOut			1
#define		cDelay1sOut				1

#define		MAX_SCI_NO				1	// Maxmam Sci-port Number
#define		cQueueBufSize			50	// size of each queue


// constant definition
#define		cSciTypeSci				0	/*		normal sci moule 			  */
#define		cSciTypeIo2Sci			1	/*		io2sci module				  */
#define		cSciTypeCapSci			2	/*		Capsci module				  */

#define		cSciTxRdy				0	// return value of write operation
#define		cSciTxBusy				1

#define		cSciRxRdy				0	// return value of read operation
#define		cSciRxBufEmpty			1

#define		cBaudRate1200			12	// input value of change baudrate
#define		cBaudRate2400			24
#define		cBaudRate4800			48
#define		cBaudRate9600			96
#define		cBaudRate19200			92

//constant definition
#define     cSciRxRdy					0
#define	    cSciRxBusy					1

#define     cSciTxRdy					0
#define	    cSciTxBusy					1

#define			cQBufNormal			0
#define			cQBufFull			1
#define			cQBufEmpty			2

#define			cQDiscard			0
#define			cQCoverFirst		1
#define			cQCoverLast			2

//Global Macro
#define mSciAEnableRxInt()          LL_USART_EnableIT_RXNE(USART1)
#define mSciADisableRxInt()         LL_USART_DisableIT_RXNE(USART1)
#define mSciBEnableRxInt()          LL_USART_EnableIT_RXNE(USART2)
#define mSciBDisableRxInt()         LL_USART_DisableIT_RXNE(USART2)
#define mSciCEnableRxInt()          LL_USART_EnableIT_RXNE(USART3)
#define mSciCDisableRxInt()         LL_USART_DisableIT_RXNE(USART3)

#define mSciAEnableTxInt()          LL_USART_EnableIT_TC(USART1)
#define mSciADisableTxInt()         LL_USART_DisableIT_TC(USART1)
#define mSciBEnableTxInt()          LL_USART_EnableIT_TC(USART2)
#define mSciBDisableTxInt()         LL_USART_DisableIT_TC(USART2)
#define mSciCEnableTxInt()          LL_USART_EnableIT_TC(USART3)
#define mSciCDisableTxInt()         LL_USART_DisableIT_TC(USART3)


#define SCIA_RX_RDY_STATUS          LL_USART_IsActiveFlag_RXNE(USART1)
#define SCIB_RX_RDY_STATUS          LL_USART_IsActiveFlag_RXNE(USART2)
#define SCIC_RX_RDY_STATUS          LL_USART_IsActiveFlag_RXNE(USART3)

#define SCIA_TX_RDY_STATUS          LL_USART_IsActiveFlag_TC(USART1)
#define SCIB_TX_RDY_STATUS          LL_USART_IsActiveFlag_TC(USART2)
#define SCIC_TX_RDY_STATUS          LL_USART_IsActiveFlag_TC(USART3)

#define SCIA_RX_ERR_STATUS          LL_USART_IsActiveFlag_ORE(USART1)
#define SCIB_RX_ERR_STATUS          LL_USART_IsActiveFlag_ORE(USART2)
#define SCIC_RX_ERR_STATUS          LL_USART_IsActiveFlag_ORE(USART3)
#define SCIA_TX_EMP_STATUS          LL_USART_IsActiveFlag_ORE(USART1)
#define SCIB_TX_EMP_STATUS          LL_USART_IsActiveFlag_ORE(USART2)
#define SCIC_TX_EMP_STATUS          LL_USART_IsActiveFlag_ORE(USART3)


#define SCIA_RX_DATA                LL_USART_ReceiveData8(USART1)
#define SCIB_RX_DATA                LL_USART_ReceiveData8(USART2)
#define SCIC_RX_DATA                LL_USART_ReceiveData8(USART3)

#define mSciATxData(x)              USART1->TDR = x
#define mSciBTxData(x)              USART2->TDR = x
#define mSciCTxData(x)              USART3->TDR = x

#define SCIA_TXINT_EN()       mSciAEnableTxInt()           
#define SCIA_TXINT_DIS()      mSciADisableTxInt()    
#define SCIB_TXINT_EN()       mSciBEnableTxInt()    
#define SCIB_TXINT_DIS()      mSciBDisableTxInt()   
#define SCIC_TXINT_EN()       mSciCEnableTxInt()      
#define SCIC_TXINT_DIS()      mSciCDisableTxInt()        


#define  m485_RX1_EN()       {GPIOA->BSRR |= LL_GPIO_PIN_11;}
#define  m485_TX1_EN()       {GPIOA->BRR |= LL_GPIO_PIN_11;}       

#define  m485_RX2_EN()       {GPIOA->BSRR |= LL_GPIO_PIN_0;}        
#define  m485_TX2_EN()       {GPIOA->BRR |= LL_GPIO_PIN_0;}        

#define  m485_RX3_EN()               
#define  m485_TX3_EN()             


typedef	struct{
    void	*pIn;
    void	*pOut;
    void	*pStart;
    uint16_t	length;
    uint16_t 	size;
    uint16_t  step;
}QUEUE;

typedef struct
{
	unsigned char   bTxStatus;
	uint16_t  wTxLength;
	unsigned char   *pbTx;
	uint16_t  *pwTx;
	QUEUE   *pqRx;
	unsigned char   bSciType;
} SciStruct;


extern void 	sRs232Chk(uint8_t bSciID);
extern	void    sInitialSci(uint8_t bSciID,uint8_t bType);
extern	void	sSciRxISR(uint8_t	bSciID);
extern	uint8_t	sSciRead(uint8_t	bSciID,uint8_t *pBuf);
extern	void	sSciTxISR(uint8_t bSciID);
extern	uint8_t	sSciWrite(uint8_t bSciID,
									uint8_t *pstart,uint16_t wLength);
extern  uint8_t	sSciWriteBinary(uint8_t bSciID,
										uint16_t *pstart,uint16_t wLength);
extern	void	sSciChangeBaudRate(uint8_t bSciID,uint8_t bBandrate);

// external reference
extern 	void	sSciErrorChk(uint8_t bSciID,uint8_t bBandrate);
extern	uint8_t	sbSciGetRxData(uint8_t bSciID);
extern	uint8_t	sbSciGetRxRdy(uint8_t bSciID);
extern	uint8_t	sbSciGetTxRdy(uint8_t bSciID);
extern	void	sSciTxData(uint8_t bSciID,uint8_t bData);
extern	void	sSciStopTx(uint8_t bSciID);
extern	void	sSciStopRx(uint8_t bSciID);
extern	void	sSciStartRx(uint8_t bSciID);
extern	void	sSciResetRx(uint8_t bSciID);
extern	void	sSciResetTx(uint8_t bSciID);
extern	void	sQInit(QUEUE *pq,void *start,uint16_t size,uint16_t AddrStep);
extern	uint8_t	sQDataIn(QUEUE	*pq,void *pdata,uint8_t option);
extern	uint8_t	sQDataOut(QUEUE *pq,void *pdata);
extern  uint16_t  u16_Tx2RxFlag[MAX_SCI_NO];

#if cDataBufEn == 1
extern void sDataLogInit(void);
extern void sDataLog(void);
extern int16_t Gui_wLogEnable,Gui_wLogStatus,wDataLogCnt,wDataLogPointer;
extern int16_t i16_TriggerLog;
extern uint16_t uwTranmitDataBuff[4020];
extern int16_t Gui_wSampleRate,Gui_wSampleLength;
extern int16_t Gui_CH1_ID,Gui_CH2_ID,Gui_CH3_ID,Gui_CH4_ID;
#endif

#endif












































