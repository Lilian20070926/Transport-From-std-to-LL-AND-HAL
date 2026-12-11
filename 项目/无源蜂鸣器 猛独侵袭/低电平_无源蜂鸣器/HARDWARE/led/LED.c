#include "stm32f10x.h"                  // Device header
/********************************************
LED初始化
********************************************/

void led_init()
{
	GPIO_InitTypeDef GPIO_Initstructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_13;
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstructure);
}
/********************************************
LED开启
********************************************/
void led_on()
{
	GPIO_ResetBits(GPIOC,GPIO_Pin_13);
}
/********************************************
LED关闭
********************************************/
void led_off()
{
	GPIO_SetBits(GPIOC,GPIO_Pin_13);
}
/********************************************
LED状态取反
********************************************/
void led_ture()
{
	if(GPIO_ReadOutputDataBit(GPIOC,GPIO_Pin_13)==0)
	{
		GPIO_SetBits(GPIOC,GPIO_Pin_13);
	}else{
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);
	}    
}
