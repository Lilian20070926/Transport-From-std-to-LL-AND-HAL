#include "stm32f10x.h"                  // Device header
#include "stm32f10x_tim.h"
#define BEEP_TIM TIM3
#define BEEP_CHANNEL TIM_Channel_2
#define BEEP_GPIO_PIN GPIO_Pin_0
#define BEEP_GPIO_PORT GPIOB

void BEEP_PWM_Init(uint16_t arr, uint16_t psc)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBase_InitStructure;
	TIM_OCInitTypeDef TIM_OCInitstucture;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO,ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP ;
	GPIO_InitStructure.GPIO_Pin  = BEEP_GPIO_PIN;
	
	GPIO_InitStructure.GPIO_Speed= GPIO_Speed_50MHz;
	GPIO_Init(BEEP_GPIO_PORT,&GPIO_InitStructure);

	TIM_TimeBase_InitStructure.TIM_Period = arr;
	TIM_TimeBase_InitStructure.TIM_Prescaler = psc;
	TIM_TimeBase_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBase_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(BEEP_TIM,&TIM_TimeBase_InitStructure);
	
	TIM_OCInitstucture.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitstucture.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitstucture.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitstucture.TIM_Pulse = arr /2;
	TIM_OC2Init(BEEP_TIM,&TIM_OCInitstucture);
	
	TIM_OC2PreloadConfig(BEEP_TIM,TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(BEEP_TIM,ENABLE);
	
	TIM_Cmd(BEEP_TIM,ENABLE);

}
void BEEP_Setfreq(uint16_t freq)
{
	uint32_t timer_clk = 72000000;
	uint16_t arr = (timer_clk/(BEEP_TIM->PSC+1)/freq)-1;	
	TIM_SetAutoreload(BEEP_TIM,arr);
	TIM_SetCompare2(BEEP_TIM,arr/2);
}	
void BEEP_SetDuty(uint8_t duty)
{
	uint16_t arr =BEEP_TIM->ARR;
	TIM_SetCompare2(BEEP_TIM,(arr+1)*duty/100);
}	



