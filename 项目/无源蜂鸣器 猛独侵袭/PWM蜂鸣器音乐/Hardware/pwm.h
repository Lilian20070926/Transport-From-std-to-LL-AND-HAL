#ifndef __PWM_H__
#define __PWM_H__

#include "stm32f10x.h"                  // Device header

void pwm_init(void);
void pwm_settone(uint16_t Period);
#endif
