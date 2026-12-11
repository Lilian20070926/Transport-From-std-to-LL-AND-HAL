#include "stm32f10x.h"                  // Device header
void sysTick_Init(void)
{
	SysTick_Config(SystemCoreClock/1000);


}




