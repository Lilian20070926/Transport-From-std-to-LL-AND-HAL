#ifndef _TIME_H
#define _TIME_H
#include "stm32f10x.h"                  // Device header

void Timer_Init(void);
#endif
////恢复缺省配置
//void TIM_DeInit(TIM_TypeDef* TIMx);
////时基单元初始化
//void TIM_TimeBaseInit(TIM_TypeDef* TIMx, TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);
////结构体变量赋一个默认值
//void TIM_TimeBaseStructInit(TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);
////使能计数器-启动定时器
//void TIM_Cmd(TIM_TypeDef* TIMx, FunctionalState NewState);
////使能中断输出信号控制
//void TIM_ITConfig(TIM_TypeDef* TIMx, uint16_t TIM_IT, FunctionalState NewState);
////选择内部时钟
//void TIM_InternalClockConfig(TIM_TypeDef* TIMx);
////选择ITRx其他定时器的时钟
//void TIM_ITRxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_InputTriggerSource);
////选择TIx捕获通道的时钟--TIM_ICPolarity极性-ICFilter滤波器
//void TIM_TIxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_TIxExternalCLKSource,
//                                uint16_t TIM_ICPolarity, uint16_t ICFilter);
////选择ETR通过外部时钟模式1输入的时钟--TIM_ExtTRGPrescaler外部触发预分频器
//void TIM_ETRClockMode1Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,
//                             uint16_t ExtTRGFilter);
////选择ETR通过外部时钟模式2输入的时钟
//void TIM_ETRClockMode2Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, 
//                             uint16_t TIM_ExtTRGPolarity, uint16_t ExtTRGFilter);
////配置ETR引脚的预分频器、极性、滤波器参数
//void TIM_ETRConfig(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,
//                   uint16_t ExtTRGFilter);
////单独写预分频值--Prescaler写入的值-TIM_PSCReloadMode写入模式
//void TIM_PrescalerConfig(TIM_TypeDef* TIMx, uint16_t Prescaler, uint16_t TIM_PSCReloadMode);
////改变计数器的计数模式
//void TIM_CounterModeConfig(TIM_TypeDef* TIMx, uint16_t TIM_CounterMode);
////自动重装其预装功能配置
//void TIM_ARRPreloadConfig(TIM_TypeDef* TIMx, FunctionalState NewState);
////给计数器写入一个值
//void TIM_SetCounter(TIM_TypeDef* TIMx, uint16_t Counter);
////给自动重装器写入一个值
//void TIM_SetAutoreload(TIM_TypeDef* TIMx, uint16_t Autoreload);
////获取当前计数器的值
//uint16_t TIM_GetCounter(TIM_TypeDef* TIMx);
////获取当前预分频器的值
//uint16_t TIM_GetPrescaler(TIM_TypeDef* TIMx);
////下面四个获取和清除标志位
//FlagStatus TIM_GetFlagStatus(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);
//void TIM_ClearFlag(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);
//ITStatus TIM_GetITStatus(TIM_TypeDef* TIMx, uint16_t TIM_IT);
//void TIM_ClearITPendingBit(TIM_TypeDef* TIMx, uint16_t TIM_IT);
