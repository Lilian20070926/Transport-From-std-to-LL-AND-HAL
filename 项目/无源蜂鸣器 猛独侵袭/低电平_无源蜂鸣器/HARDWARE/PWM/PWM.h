#ifndef _PWM_H
#define _PWM_H
#include "stm32f10x.h"                  // Device header

void PWM_Init(void);
void PWM_SetCompare1(uint16_t compare);
#endif
