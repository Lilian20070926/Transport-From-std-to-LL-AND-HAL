#include "stm32f10x.h"                  // Device headerint
#include "PWM.h"
#include "Delay.h"
#include "OLED.h"
#include "IC.h"

uint8_t i;
int main(void)
{
	OLED_Init();
	PWM_Init();
	IC_Init();
	
	OLED_ShowString(1,1,"freq 00000hz");
	
	PWM_SetPrescaler(720-1);
	PWM_SetCompare1(50);
	
	while(1)
	{
		OLED_ShowNum(1,2,Ic_GetFreq(),5);
		
	
	}	




}




