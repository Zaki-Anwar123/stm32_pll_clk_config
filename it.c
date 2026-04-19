/*
 * it.c
 *
 *  Created on: Feb 17, 2026
 *      Author: zakia
 */

#include "main.h"

extern  UART_HandleTypeDef huart;

void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();

}


