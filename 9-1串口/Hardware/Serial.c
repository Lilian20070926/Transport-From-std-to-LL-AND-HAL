#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

uint8_t Serial_TxPacket[4];
uint8_t Serial_RxPacket[4];
uint8_t SErial_RxFlag;


void Serial_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_Initstructure;
	USART_Initstructure.USART_BaudRate = 9600;
	USART_Initstructure.USART_HardwareFlowControl =USART_HardwareFlowControl_None ;
	USART_Initstructure.USART_Mode = USART_Mode_Tx;
	USART_Initstructure.USART_Parity = USART_Parity_No;
	USART_Initstructure.USART_StopBits = USART_StopBits_1;
	USART_Initstructure.USART_WordLength = USART_WordLength_8b;
	
	
	USART_Init(USART1,&USART_Initstructure);
	
	USART_Cmd(USART1,ENABLE);
	
}
void Serial_SendByte(uint8_t Byte)
{
	USART_SendData(USART1,Byte);
	while (USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);

}
void Serial_SendArray(uint8_t *Array,uint16_t Length)
{
	uint16_t i;
	for (i =0;i<Length;i++)
	{
		Serial_SendByte(Array[i]);
	
	}



}
void Serial_SendString(char *String)
{
	uint8_t i;
	for (i = 0;String[i]!=0;i++)
	{
		Serial_SendByte(String[i]);
	
	}


}



uint32_t Serial_Pow(uint32_t x,uint32_t Y)

{
	uint32_t Result = 1;
	while (Y--)
	{
		Result*=x;
	
	
	}
	return Result;

}

void Serial_SendNumber(uint32_t Number,uint8_t Length)
{
	uint8_t i;
	for (i=0;i<Length;i++)
	{
			Serial_SendByte(Number/Serial_Pow(10,Length -1-i)%10 +0x30);

	
	
	}
	
}


