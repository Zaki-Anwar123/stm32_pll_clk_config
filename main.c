/*
 * main.c
 *
 *  Created on: Feb 18, 2026
 *      Author: zakia
 */
#include "main.h"
#include "string.h"
#include "main.h"
#include "ctype.h"
#include <stdio.h>

void USART_INIT(void);
void Error_Handle(void);
void PLL_CLKConfig(uint8_t clkspeed);



UART_HandleTypeDef huart ;

char mssg[100];



int main()
{
	HAL_Init();


	PLL_CLKConfig(clkspeed_24);




 USART_INIT();

 sprintf(mssg, "The sysclk freq is is %ld\n", HAL_RCC_GetSysClockFreq());
  HAL_UART_Transmit(&huart, (uint8_t*)mssg, strlen(mssg), HAL_MAX_DELAY);

  sprintf(mssg, "The Hclk freq is is %ld\n", HAL_RCC_GetHCLKFreq());
   HAL_UART_Transmit(&huart, (uint8_t*)mssg, strlen(mssg), HAL_MAX_DELAY);

  sprintf(mssg, "The apb1clk freq is is %ld\n", HAL_RCC_GetPCLK1Freq());
  HAL_UART_Transmit(&huart, (uint8_t*)mssg, strlen(mssg), HAL_MAX_DELAY);

  sprintf(mssg, "The apb2clk freq is is %ld\n", HAL_RCC_GetPCLK2Freq());
  HAL_UART_Transmit(&huart, (uint8_t*)mssg, strlen(mssg), HAL_MAX_DELAY);











while(1);



}


void PLL_CLKConfig(uint8_t clkspeed)
{
	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	memset(&osc_init, 0, sizeof(osc_init));
	memset(&clk_init, 0, sizeof(clk_init));

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_ON;
	osc_init.PLL.PLLSource =  RCC_PLLSOURCE_HSE;
	osc_init.PLL.PLLState = RCC_PLL_ON;

	uint8_t flash;
	switch (clkspeed)
		{
	case clkspeed_24: {
		osc_init.PLL.PLLMUL = RCC_PLL_MUL3;

		  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
				                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

		  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		  clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		  clk_init.APB2CLKDivider = RCC_HCLK_DIV1;
		  flash = FLASH_LATENCY_0;
		break;
	               }
	case clkspeed_48 : {
		osc_init.PLL.PLLMUL = RCC_PLL_MUL4;

		  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
				  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
						                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

				  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
				  clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
				  clk_init.APB2CLKDivider = RCC_HCLK_DIV1;
				  flash = FLASH_LATENCY_1;
				break;
	}

	case clkspeed_72 : {
			osc_init.PLL.PLLMUL = RCC_PLL_MUL9;


			  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
							  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
									                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

							  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
							  clk_init.APB1CLKDivider = RCC_HCLK_DIV4;
							  clk_init.APB2CLKDivider = RCC_HCLK_DIV2;
							  flash = FLASH_LATENCY_2;
							break;
					break;
		}
		}


	if ( HAL_RCC_OscConfig(&osc_init) != HAL_OK)
	{

		Error_Handle();
	}



	if (HAL_RCC_ClockConfig(&clk_init, flash) != HAL_OK)
	{
		Error_Handle();
	}

	HAL_SYSTICK_Config(flash);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

}





void USART_INIT(void)

{

huart.Instance = USART2;
huart.Init.BaudRate = 115200;
huart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
huart.Init.Mode= UART_MODE_TX_RX;
huart.Init.OverSampling = UART_OVERSAMPLING_16;
huart.Init.Parity = UART_PARITY_NONE;
huart.Init.StopBits = UART_STOPBITS_1;
huart.Init.WordLength = UART_WORDLENGTH_8B;

if(HAL_UART_Init(&huart) != HAL_OK)
{
	Error_Handle();
}

}

void Error_Handle(void)
{
  while(1);
}

void SysClkConfig()
{

}









