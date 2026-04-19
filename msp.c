/*
 * msp.c
 *
 *  Created on: Feb 17, 2026
 *      Author: zakia
 */
#include "main.h"

 void HAL_MspInit(void)
{
  ////three things have to be done

	///1. set the priority grouping
	    HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	///2. Enable the required system level exception for the mx processor
	  SCB->SHCSR |= (0x7 << 16);

	///3. Configure the priority for the system exception
	  HAL_NVIC_SetPriority(  MemoryManagement_IRQn, 0, 0);
	  HAL_NVIC_SetPriority(  UsageFault_IRQn, 0, 0);
	  HAL_NVIC_SetPriority(  BusFault_IRQn  , 0, 0);

}

 void HAL_UART_MspInit(UART_HandleTypeDef *huart)
 {
 	 GPIO_InitTypeDef gpiotx;
 ///1. Enable the clock
  __HAL_RCC_USART2_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  ////pin muxing

  gpiotx.Mode = GPIO_MODE_AF_PP;
  gpiotx.Pin = GPIO_PIN_2;
  gpiotx.Pull = GPIO_PULLUP;
  gpiotx.Speed = GPIO_SPEED_HIGH;
  HAL_GPIO_Init(GPIOA, &gpiotx);

  ///for pa3
  gpiotx.Pin = GPIO_PIN_3;
  HAL_GPIO_Init(GPIOA, &gpiotx);

  ////Enable the IRQ AND set up the  priotrity
  HAL_NVIC_EnableIRQ( USART2_IRQn );
  HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);




 }


