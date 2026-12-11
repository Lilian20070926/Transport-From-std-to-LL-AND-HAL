#include "stm32f10x.h"                  // Device header
#include "Music.h"
#include "BEEP.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "oled.h"

/* 两只老虎 歌单 C调 4/4 */
STRUCT_MUSIC_NOTE_TYPEDEF twoTigers_notes[32] = {
    /* 两只老虎 */
    {M1, 4}, {M2, 4}, {M3, 4}, {M1, 4},
    /* 两只老虎 */
    {M1, 4}, {M2, 4}, {M3, 4}, {M1, 4},
    /* 跑得快 */
    {M3, 4}, {M4, 4}, {M5, 8},
    /* 跑得快 */
    {M3, 4}, {M4, 4}, {M5, 8},
    /* 一只没有眼睛 */
    {M5, 3}, {M6, 1}, {M5, 3}, {M4, 1}, {M3, 4}, {M1, 4},
    /* 一只没有耳朵 */
    {M5, 3}, {M6, 1}, {M5, 3}, {M4, 1}, {M3, 4}, {M1, 4},
    /* 真奇怪 */
    {M1, 4}, {M5, 4}, {M1, 8},
    /* 真奇怪 */
    {M1, 4}, {M5, 4}, {M1, 8},
};

/* 生日快乐 歌单 F调 3/4 -->目前使用的是C调 */
STRUCT_MUSIC_NOTE_TYPEDEF birthday_notes[25] = {
    /* 祝你生日快乐 */
    {L5, 3}, {L5, 3}, {L6, 6}, {L5, 6}, {M1, 6}, {L7, 12},
    /* 祝你生日快乐 */
    {L5, 3}, {L5, 3}, {L6, 6}, {L5, 6}, {M2, 6}, {M1, 12},
    /* 祝你生日快乐 */
    {L5, 3}, {L5, 3}, {M5, 6}, {M3, 6}, {M1, 6}, {L7, 6}, {L6, 6},
    /* 祝你生日快乐 */
    {M4, 4}, {M4, 1}, {M3, 3}, {M1, 3}, {M2, 6}, {M2, 12},
};

/* 孤勇者  歌单 A调 4/4 -->目前使用的是C调 */
STRUCT_MUSIC_NOTE_TYPEDEF elope_notes[27] = {
    /* 爱你孤身走暗巷 */
    {M6, 1}, {M7, 1}, {H1, 1}, {H2, 1}, {M7, 1}, {H1, 1},{H1, 2},
    /* 爱你不跪的模样 */
    {H1, 1}, {M7, 1}, {H1, 1}, {H2, 1}, {M7, 1}, {H1, 1},{H1, 2},
    /* 爱你对峙过绝望不肯哭一场 */
    {H1, 1}, {H2, 1}, {H3, 1}, {H2, 1}, {H3, 1}, {H2, 1},{H3, 2}, {H3, 2}, {H3, 1}, {H2, 1},{H3, 2}, {H5, 2}, {H3, 2},
};



STRUCT_MUSIC_NOTE_TYPEDEF *notes[SONG_MAX] = {
    birthday_notes, /* 生日快乐 */
    twoTigers_notes,/* 两只老虎 */
    elope_notes     /* 私奔 */
};




//静态歌曲列表
STRUCT_BEEP_MUSIC_TYPEDEF myMusic[SONG_MAX] = {
    {true, 10, 0, 0, 0, 0, 25, "Happy Birthday", birthday_notes, 0, 0},
    {true, 10, 0, 0, 0, 0, 32, "Two Tigers",     twoTigers_notes, 0, 0},
    {true, 10, 0, 0, 0, 0, 27, "Elope",          elope_notes, 0, 0},
};

static STRUCT_BEEP_MUSIC_TYPEDEF *cur_music;    /* 当前播放歌曲指针 */
static ENUM_MUSIC_MODE_TYPEDEF music_mode;      /* 歌单播放模式 */
 
// 音乐播放器初始化函数
void music_init(void)
{
    unsigned char i;
    
    /* 加载所有歌曲的歌单数据 */
    for(i=0; i<SONG_MAX; i++) {
        /* 为notes成员分配内存 */
        myMusic[i].notes = (STRUCT_MUSIC_NOTE_TYPEDEF *)malloc(myMusic[i].total_tone * sizeof(STRUCT_MUSIC_NOTE_TYPEDEF));
        /* 使用memcpy函数复制歌曲音符数据 */
        memcpy(myMusic[i].notes, notes[i], myMusic[i].total_tone * sizeof(STRUCT_MUSIC_NOTE_TYPEDEF));
    }
 
    /* 使用循环链表连接所有的歌曲 */
    for(i=0; i<SONG_MAX; i++) {
        (i == 0)          ? (myMusic[0].pre_music = &myMusic[SONG_MAX-1])  : (myMusic[i].pre_music = &myMusic[i-1]);
        (i == SONG_MAX-1) ? (myMusic[SONG_MAX-1].next_music = &myMusic[0]) : (myMusic[i].next_music = &myMusic[i+1]);
    }
    
    cur_music = &myMusic[0];    /* 初始化歌曲指针指向第一首歌 */
    music_mode = MODE_SONGLE;    /* 初始化播放模式为顺序播放模式 */
}


// 蜂鸣器音乐播放器入口处理函数
void beep_music_handler(void)
{
    // 判断歌曲不存在 或 按下暂停键 就退出播放 
    if(cur_music == NULL || cur_music->isPause == true) {
        beep_enable(false);
			  OLED_ShowNum(0,4,5,1,16);
        return;
    }
		
  // 如果当前音符的索引curr_tone大于等于总音符数total_tone，则切换到下一首歌曲 
    if(cur_music->curr_tone >= cur_music->total_tone) {
        music_switch_next();
			OLED_ShowNum(0,4,6,1,16);
    }
		
  //  如果当前歌曲的重复次数repeat_cnt大于等于设定的重复次数repeats，则重置重复计数器，并将当前音符索引指向下一个音符，同时更新重复次数为下一个音符的持续时间。
    if(cur_music->repeat_cnt >= cur_music->repeats) {
        cur_music->repeat_cnt = 0;
        cur_music->curr_tone ++;
        cur_music->repeats = cur_music->notes[cur_music->curr_tone].duration;
			OLED_ShowNum(0,4,7,1,16);
    }
		
  // 根据当前音符的音量和频率设置蜂鸣器的音调和音量，播放该音符。
    beep_settings(cur_music->volume, cur_music->notes[cur_music->curr_tone].frequency, 1);
		
   // 增加当前歌曲的重复计数器值。 
    cur_music->repeat_cnt ++;
		OLED_ShowString(0,6,"                   ",16);
		OLED_ShowString(0,6,cur_music->song_title,16);
}

//音乐播放器 暂停播放音乐
void music_pause_playback(void)
{
    cur_music->isPause = true;
}
 
// 音乐播放器 恢复播放音乐
void music_resume_playback(void)
{
    cur_music->isPause = false;
}
 
// 音乐播放器 设置音量大小 volume - 音量 0-100
void music_set_volume(uint8_t volume)
{
    cur_music->volume = volume;
}
 
// 音乐播放器 获取音量大小 volume - 音量 0-100
unsigned char music_get_volume(void)
{
    return (cur_music->volume);
}
 
// 音乐播放器 设置歌曲播放模式 mode - 模式 顺序 单曲 随机
void music_set_mode(ENUM_MUSIC_MODE_TYPEDEF mode)
{
    music_mode = mode;
}
 
// 音乐播放器 获取歌曲播放模式 mode - 模式 顺序 单曲 随机
ENUM_MUSIC_MODE_TYPEDEF music_get_mode(void)
{
    return (music_mode);
}
 
// 音乐播放器 切换上一首
void music_switch_previous(void)
{
    if(cur_music->pre_music != NULL) {
        /* 先清除正在播放的歌曲进度 */
        cur_music->isPause = true;
        cur_music->repeats = 0;
        cur_music->repeat_cnt = 0;
        cur_music->curr_tone = 0;
        cur_music->tone_cnt = 0;
        
        cur_music = cur_music->pre_music;
        cur_music->isPause = false;
    }
}
 
//生成指定范围内的随机整数 min-max 指定范围
static int myRandom(int min, int max)
{
    return min + rand() % (max - min + 1);
}
 
// 音乐播放器 切换下一首
void music_switch_next(void)
{
    if(cur_music->next_music != NULL) {
        /* 清除正在播放的歌曲进度 */
        cur_music->repeats = 0;
        cur_music->repeat_cnt = 0;
        cur_music->curr_tone = 0;
        cur_music->tone_cnt = 0;
        
        switch(music_mode) {
            case MODE_ORDER: {
                cur_music->isPause = true;
                cur_music = cur_music->next_music;
                cur_music->isPause = false;
            }break;
            
            case MODE_SONGLE: {
                
            }break;
            
            case MODE_RANDOM: {
                cur_music->isPause = true;
                cur_music = &myMusic[myRandom(0, SONG_MAX-1)];
                cur_music->isPause = false;
            }break;
            
            default: break;
        }
    }
}
