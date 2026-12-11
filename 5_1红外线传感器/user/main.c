#include "stm32f10x.h"                  // Device headerint
#include "OLED.h"
#include "countsensor.h"


int main(void)
{
	OLED_Init();
	countsensor_Init();
	OLED_ShowString(1,1,"Count:");
	
	
	
	while(1)
	{
		OLED_ShowNum(1,7,countsensor_Get(),5);
	
	}	




}




