/******************************************************************************
 * Copyright(c), Liyuan Rectifier Co.,Ltd
 * File Name: interrupt.c
 * Description: The ISR functions.
 * Author:	Xue Miller
 * Version: 00
 * Date:
 * ***************************************************************************/
#include "App.h"
#include "UartFunction.h"
#include "RTOS_APP.h"
#include "DataProcTask.h"

void USART2_IRQ(void)
{
	/* Check RXNE flag value in ISR register */
	if (LL_USART_IsActiveFlag_RXNE(USART2) && LL_USART_IsEnabledIT_RXNE(USART2))
	{
		sUartRxISR(SCIB);
	}
	else if(LL_USART_IsActiveFlag_TC(USART2) && LL_USART_IsEnabledIT_TC(USART2))
	{
		sUartTxISR(SCIB);
	}
	else
	{
		/* Call Error function */
	}
}

/**
  * @brief This function handles LPUART1 global interrupt.
  */
void USART1_IRQ(void)
{
	/* Check RXNE flag value in ISR register */
	if (LL_USART_IsActiveFlag_RXNE(USART1) && LL_USART_IsEnabledIT_RXNE(USART1))
	{
		sUartRxISR(SCIA);
	}
	else if(LL_USART_IsActiveFlag_TC(USART1) && LL_USART_IsEnabledIT_TC(USART1))
	{
		sUartTxISR(SCIA);
	}
	else
	{
		
	}

}


void TIM2_IRQ(void)
{
	if(LL_TIM_IsActiveFlag_UPDATE(TIM2) == SET)
  {
    LL_TIM_ClearFlag_UPDATE(TIM2);
		CalArc();
    sRTOSTimerTicker();
		check_sciTurntoRCV();
    sci_tim_check(SCIA);
    sci_tim_check(SCIB);
  }
}

/*__weak void DMA2_Channel1_IRQHandler(void)
{
	//uint16_t j;
  //if(LL_DMA_IsActiveFlag_TC1(DMA2) == 1)
  if(DMA2->ISR & DMA_ISR_TCIF1)
  {
		//LL_DMA_ClearFlag_TC1(DMA2);
		DMA2->IFCR |= DMA_ISR_TCIF1; //Clear the DMA flag

  }
}
*/

/*__weak void DMA1_Channel1_IRQHandler(void)
{
	
  //if(LL_DMA_IsActiveFlag_TC1(DMA2) == 1)
  if(DMA1->ISR & DMA_ISR_TCIF1)
  {
    //LL_DMA_ClearFlag_TC1(DMA2);
    DMA1->IFCR |= DMA_ISR_TCIF1; //Clear the DMA flag
    
  
  }
}
*/







