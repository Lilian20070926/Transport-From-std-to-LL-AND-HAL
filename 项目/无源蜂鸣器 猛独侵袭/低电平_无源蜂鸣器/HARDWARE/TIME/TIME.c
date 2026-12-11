#include "stm32f10x.h"                  // Device header
#include "TIME.h"
#include "Music.h"
/************************
定时器初始化
************************/
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);//开启时钟
	TIM_InternalClockConfig(TIM3);//选择内部时钟-可以不写默认内部
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;//指定时钟分频-和滤波频率有关
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;//计数器模式
	TIM_TimeBaseInitStructure.TIM_Period=2000-1;//ARR自动重装器的值
	TIM_TimeBaseInitStructure.TIM_Prescaler=7200-1;//PSC预分频器的值72Mhz分频7200得10HZ计数10000约等于1s
	//72000000/7200-1/10000-1≈1s  （M百万）
	//时间(S)=ARP/(72MHZ/PSC)
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;//重复计数器的值-高级定时器使用
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);//时基初始化--会立刻生效
	
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);//解决一上电就进入中断的情况
	
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);//开启定时器中断到NVIC的通路
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//优先级分组
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn;//中断通道
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;//中断使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//抢占优先级
  NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;//中断优先级	
  NVIC_Init(&NVIC_InitStructure);//nvic初始化
	TIM_Cmd(TIM3,ENABLE);//启动定时器
}
void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET)
	{
		beep_music_handler();
		
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);
	}
}

