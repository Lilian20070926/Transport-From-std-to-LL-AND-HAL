#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

uint8_t RxData;

int main(void)
{
	OLED_Init();
	
	
	Serial_Init();
	
	Serial_TxPacket[0] = 0x01;
	Serial_TxPacket[1] = 0x02;
	Serial_TxPacket[2] = 0x03;
	Serial_TxPacket[3] = 0x03;
	
	Serial_SendPacket();
	
	while (1)
	{
		if (Serial_GetRxFlag() ==1)
		{
			OLED_ShowHexNum(1,1,Serial_RxPacket[0],2);
		
		}
		
	}
}
