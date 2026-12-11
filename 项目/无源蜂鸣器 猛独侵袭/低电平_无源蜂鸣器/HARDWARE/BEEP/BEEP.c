#include "stm32f10x.h"                  // Device header
#include "BEEP.h"
//typedef enum {FALSE = 0,TRUE = 1} bool;

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;//复用推挽输出--定时器控制
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period=1000-1;//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler=72-1;//PSC    500us
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
	
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure) ;//给结构体赋初值防止部分未赋值出现问题
	TIM_OCInitStructure.TIM_OCMode=TIM_OCMode_PWM1;//输出比较模式
	TIM_OCInitStructure.TIM_OCPolarity=TIM_OCPolarity_High;//输出比较极性
	TIM_OCInitStructure.TIM_OutputState=TIM_OutputState_Enable;//输出使能
	TIM_OCInitStructure.TIM_Pulse=0;//设置CCR寄存器的值
	
	TIM_OC1Init(TIM2,&TIM_OCInitStructure);
	
	TIM_Cmd(TIM2,ENABLE);
	
}

/*
设置蜂鸣器输出音量 
sound -音量 0-100
*/
void beep_set_sound(uint8_t sound)
{
    TIM_SetCompare1(TIM2, sound);
}

/*
设置蜂鸣器输出频率  
freq 频率 音调
*/
void beep_set_freq(uint8_t freq)
{
    TIM_PrescalerConfig(TIM2, freq, TIM_PSCReloadMode_Immediate);
}
/*
设置蜂鸣器是否输出 
enable true-使能 false-失能
*/
void beep_enable(bool enable)
{
    if(enable == TRUE) {
        TIM_Cmd(TIM2, ENABLE);
    }
    else {
        TIM_Cmd(TIM2, DISABLE);
    }
}
 
/*
设置蜂鸣器播放音乐的音量 音调 使能
sound - 音量 0-100
freq  - 音调(蜂鸣器频率)
enable - 开/关蜂鸣器
*/
void beep_settings(uint8_t sound, uint8_t freq, bool enable)
{
    beep_set_sound(sound);
    beep_set_freq(freq);
    beep_enable(enable);
}
