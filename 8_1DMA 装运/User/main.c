#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "MYDMA.h"

uint8_t DetaA[] = {0x01,0x02,0x03,0x04};
uint8_t DetaB[] = {0,0,0,0};
int main(void)
{
	OLED_Init();	
	MyDMA_Init((uint32_t)DetaA,(uint32_t)DetaB,4);

	OLED_ShowString(1,1,"DetaA");
	OLED_ShowString(3,1,"DetaA");
	OLED_ShowHexNum(1,8,(uint32_t)DetaA,8);
	OLED_ShowHexNum(3,8,(uint32_t)DetaB,8);
	                
	OLED_ShowHexNum(2,1,DetaA[0],2);
	OLED_ShowHexNum(2,4,DetaA[1],2);
	OLED_ShowHexNum(2,7,DetaA[2],2);
	OLED_ShowHexNum(2,10,DetaA[3],2);
	OLED_ShowHexNum(4,1,DetaB[0],2);
	OLED_ShowHexNum(4,4,DetaB[1],2);
	OLED_ShowHexNum(4,7,DetaB[2],2);
	OLED_ShowHexNum(4,10,DetaB[3],2);
	
	
	                
	
	while (1)
	{
		DetaA[0]++;
		DetaA[1]++;
		DetaA[2]++;
		DetaA[3]++;
		OLED_ShowHexNum(2,1,DetaA[0],2);
		OLED_ShowHexNum(2,4,DetaA[1],2);
		OLED_ShowHexNum(2,7,DetaA[2],2);
		OLED_ShowHexNum(2,10,DetaA[3],2);
		OLED_ShowHexNum(4,1,DetaB[0],2);
		OLED_ShowHexNum(4,4,DetaB[1],2);
		OLED_ShowHexNum(4,7,DetaB[2],2);
		OLED_ShowHexNum(4,10,DetaB[3],2);
		
		Delay_ms(1000);
		MyDMA_Transfer();
		OLED_ShowHexNum(2,1,DetaA[0],2);
		OLED_ShowHexNum(2,4,DetaA[1],2);
		OLED_ShowHexNum(2,7,DetaA[2],2);
		OLED_ShowHexNum(2,10,DetaA[3],2);
		OLED_ShowHexNum(4,1,DetaB[0],2);
		OLED_ShowHexNum(4,4,DetaB[1],2);
		OLED_ShowHexNum(4,7,DetaB[2],2);
		OLED_ShowHexNum(4,10,DetaB[3],2);
		Delay_ms(1000);

	}
}
