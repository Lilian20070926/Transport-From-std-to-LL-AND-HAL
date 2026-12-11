#include "stm32f10x.h"                  // Device headerint
#include "OLED.h"
#include "timer.h"
#include "encoder.h"
#include "Delay.h"
uint16_t num;



int main(void)
{
	OLED_Init();
	Timer_Init();
	Encoder_Init();
	
	OLED_ShowString(1,1,"CNT");
	
	while(1)
	{
		
		OLED_ShowSignedNum(1,5,Encoder_Get(),5);
		Delay_ms(1000);
	}	

 


}
void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2,TIM_IT_Update) == SET)
	{		
		num ++ ;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}	


}



