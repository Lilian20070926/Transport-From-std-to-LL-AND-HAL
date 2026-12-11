#include "stm32f10x.h"                  // Device header
#include "Delay.h"
/********************************************
独立按键初始化
********************************************/ 
void key_init()
{
	GPIO_InitTypeDef GPIO_Initstructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4;
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
}
/********************************************
独立按键检测
返回数值
********************************************/
uint16_t key_num(void)
{
	uint16_t key_num=0;
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==0);
		Delay_ms(20);
		key_num=1;
	}
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0);
		Delay_ms(20);
		key_num=2;
	}
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==0);
		Delay_ms(20);
		key_num=3;
	}
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0);
		Delay_ms(20);
		key_num=4;
	}
	return key_num;
}
