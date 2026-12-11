#ifndef _MUSIC_H
#define _MUSIC_H
#define BEEP_TIM TIM3




typedef struct{
	uint16_t freq;
	uint16_t duration;
}MusicNote;
extern MusicNote HappyBirthday[];
void BEEP_Setfreq(uint16_t freq);

void BEEP_PlayMusic(MusicNote*MusicNote);


#endif
