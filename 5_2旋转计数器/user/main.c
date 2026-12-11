#include "stm32f10x.h"                  // Device headerint
#include "OLED.h"
#include "countsensor.h"
#include "encoder.h"

int16_t num;

int main(void)
{
	OLED_Init();
	encoder_Init();
	OLED_ShowString(1,1,"Num:");
	
	
	
	while(1)
	{
		num += encoder_Get();
		OLED_ShowSignedNum(1,5,num,5);
	
	}	




}




