#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "music.h"
#include "systick.h"
void sysTick_Init(void);

int main(void)
{
	OLED_Init();
	sysTick_Init();
	BEEP_PWM_Init(0,71);
	
	while (1)
	{
		BEEP_PlayMusic(HappyBirthday);
		Delay_ms(2000);
		
	}
}
