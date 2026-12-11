#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void key_init(void)
{
	GPIO_InitTypeDef GPIO_struct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	
	GPIO_struct.GPIO_Mode  = GPIO_Mode_IPU;
	GPIO_struct.GPIO_Pin   = GPIO_Pin_0;
	GPIO_struct.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB, &GPIO_struct);  //GPIO模式配置		
}

uint8_t get_keynum(void)
{
	uint8_t keynum=0;
	if (GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0);
		Delay_ms(20);
		keynum=1;
	}		
	
	return keynum;
}



