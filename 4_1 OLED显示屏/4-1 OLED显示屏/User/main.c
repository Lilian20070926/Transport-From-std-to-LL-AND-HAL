#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

int main(void)
{
	OLED_Init();
	
	OLED_ShowChar(1, 1, 'A');
	OLED_ShowString(2,1,"Hello world");
	OLED_ShowNum(3,1,12345,7);
	
	OLED_ShowBinNum(4,1,0xAAAA,16);
	OLED_Clear();
	while (1)
	{
		
	}
}
