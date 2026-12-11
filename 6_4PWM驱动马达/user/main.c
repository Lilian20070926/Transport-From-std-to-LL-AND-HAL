#include "stm32f10x.h"                  // Device headerint
#include "motor.h"
#include "Delay.h"
#include "OLED.h"
#include "key.h"
uint8_t keynum;
int8_t speed;

int main(void)
{
	OLED_Init();
	motorInit();
	Key_Init();
	OLED_ShowString(1,1,"SPEED");
	
	while(1)
	{
		keynum = Key_GetNum();
		if(keynum == 1)
		{
			speed += 20;
			if(speed>=100)
			{
				speed = -100;
			}
				motor_setspeed(speed);	
			OLED_ShowSignedNum(1,7,speed,3);
		}
	
	}	




}




