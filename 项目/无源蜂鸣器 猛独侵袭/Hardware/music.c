#include "stm32f10x.h"                  // Device header
#include "stm32f10x.h"
#include "Delay.h"
#include "PWM.h"
#define BEEP_TIM TIM3
void BEEP_Setfreq(uint16_t freq);

#define L1 262    // 低音Do
#define L2 294    // 低音Re
#define L3 330    // 低音Mi
#define L4 349    // 低音Fa
#define L5 392    // 低音Sol
#define L6 440    // 低音La
#define L7 494    // 低音Si
 
#define M1 523    // 中音Do
#define M2 587    // 中音Re
#define M3 659    // 中音Mi
#define M4 698    // 中音Fa
#define M5 784    // 中音Sol
#define M6 880    // 中音La
#define M7 988    // 中音Si
 
#define H1 1047   // 高音Do
#define H2 1175
#define H3 1319
#define H4 1397
#define H5 1568
#define H6 1760

#define Duration8th 192
#define Duration4th 384
#define Duration6th 577



typedef struct{
	uint16_t freq;
	uint16_t duration;
}MusicNote;
MusicNote HappyBirthday[] = {
    {H2, Duration6th}, {H1, Duration6th}, {H3, Duration4th}, {H2, 769}, {H1, 769},{H2, Duration6th}, {H1, Duration6th}, {H3, Duration4th}, {H2, 769}, {H1, 769},
	{H2, Duration6th},{H1,Duration6th},{H3,Duration4th},{H2, 769},{H1,769},{H2, Duration6th},{H1,Duration6th},{H3,Duration4th},{H2, 769},{H1,769},
    {H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{H2,Duration8th},{H2,769},{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration4th},	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{H2,Duration8th},{H2,769},{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{0,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L5,Duration4th},{0,Duration8th},{L5,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M5,Duration8th},{M5,Duration8th},{M3,Duration8th},{M3,Duration8th},
	{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L6,Duration4th},{0,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},{M3,8},{M2,Duration8th},{M1,Duration8th},{L5,Duration4th},{0,Duration8th},{L5,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},
	{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L5,Duration4th},{0,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M5,Duration8th},{M5,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L6,Duration4th},{0,Duration4th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{H2,Duration8th},{H2,769},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration4th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L5,4},{0,Duration8th},{L5,4},{L5,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M5,Duration8th},{M5,Duration8th},{M3,Duration8th},{M3,Duration8th},
	{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L6,Duration4th},{0,Duration8th},{L5,Duration8th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{H2,Duration8th},{H2,769},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration4th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th},{H2, 769},
	{H3, Duration8th}, {H2, Duration8th}, {H1, Duration8th}, {H2, Duration8th}, {H3, Duration4th}, {H5, Duration4th},
	{H6,Duration8th},{H5,Duration8th},{H3,Duration8th},{H5,Duration8th},{H3,Duration8th},{H2,Duration8th},{H1,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L5,Duration4th},{0,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M5,Duration8th},{M5,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L6,Duration4th},{0,Duration4th},
	{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M6,Duration8th},{0,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{M1,Duration8th},{M2,Duration8th},{M3,Duration8th},{M2,Duration8th},{M1,Duration8th},{L5,Duration4th},{0,Duration8th},{L5,Duration8th},
	{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M3,Duration8th},{M5,Duration8th},{M5,Duration8th},{M3,Duration8th},{M5,Duration8th},
	{M6,Duration8th},{0,Duration8th},{H1,Duration8th},{0,Duration8th},{H1,Duration8th},{M5,Duration8th},{M6,Duration8th},{H3,Duration8th},{H2,Duration4th},{H1,Duration8th},{M6,Duration6th},{H1,Duration4th},{H2,Duration6th},
	{0,Duration4th},{M5,Duration8th},{M6,Duration8th},{H3,Duration8th},{H2,Duration4th},{H1,Duration8th},{M6,Duration4th},{H1,Duration4th},{H1,Duration6th},{0,Duration8th},{M5,Duration8th},{M6,Duration8th},{H3,Duration8th},
	{H2,Duration4th},{H1,Duration8th},{M6,Duration6th},{H1,Duration4th},{M7,Duration4th},{H1,Duration4th},{H5,Duration4th},{H3,Duration4th},
	{H3,Duration4th},{H2,Duration8th},{H1,Duration8th},{H1,Duration4th},{H5,Duration4th},{H3,Duration6th},{0,Duration8th},{M5,Duration8th},{M6,Duration8th},{H3,Duration8th},{H2,Duration4th},{H1,Duration8th},{M6,Duration4th},{H1,Duration4th},
	{H2,Duration6th},{0,Duration8th},{M5,Duration8th},{M6,Duration8th},{H3,Duration8th},{H2,Duration4th},{H1,Duration8th},{M6,Duration8th},{M6,Duration8th},{H1,Duration8th},{H1,Duration6th},{0,Duration8th},
	{H3,Duration8th},{H3,Duration8th},{H3,Duration8th},{H3,Duration4th},{H5,Duration4th},{H2,Duration4th},{H3,Duration8th},{H1,Duration8th},
	{H1,Duration4th},{H2,Duration4th},{H3,Duration4th},{H2,Duration8th},{H1,Duration8th},
	
	
	
	
	
	
	
	
    {0, 0} };




void BEEP_PlayMusic(MusicNote*MusicNote)
{
	uint8_t i = 0;
	while (MusicNote[i].freq != 0)
	{
		if(MusicNote[i].freq == 0)
		{
			TIM_Cmd(BEEP_TIM,DISABLE);
		}
		else
		{
			BEEP_Setfreq(MusicNote[i].freq);
			TIM_Cmd(BEEP_TIM,ENABLE);
		}
		Delay_ms(MusicNote[i].duration);
		i++;		
	}
	TIM_Cmd(BEEP_TIM,DISABLE);
	
}
