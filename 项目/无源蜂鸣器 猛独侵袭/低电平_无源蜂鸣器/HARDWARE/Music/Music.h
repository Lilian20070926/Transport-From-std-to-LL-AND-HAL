#ifndef _MUSIC_H
#define _MUSIC_H

#include "stm32f10x.h"
#include "stdbool.h"

#define  proport          72000 	//Tclk/(arr+1)=72000000/(1000)

//根据Tout= ((arr+1)*(psc+1))/Tclk推出psc值就是本句define定义的值，Tout为音调频率131Hz的倒数，Tclk=72MHz                                                
#define  L1       ((proport/262)-1)//低调　do 的频率
#define  L2       ((proport/296)-1)//低调　re 的频率
#define  L3       ((proport/330)-1)//低调　mi 的频率
#define  L4       ((proport/349)-1)//低调　fa 的频率
#define  L5       ((proport/392)-1)//低调　sol 的频率
#define  L6       ((proport/440)-1)//低调　la 的频率
#define  L7       ((proport/494)-1)//低调　si 的频率
                                               
#define  M1       ((proport/523)-1)//中调　do 的频率
#define  M2       ((proport/587)-1)//中调　re 的频率
#define  M3       ((proport/659)-1)//中调　mi 的频率
#define  M4       ((proport/699)-1)//中调　fa 的频率
#define  M5       ((proport/784)-1)//中调　sol的频率
#define  M6       ((proport/880)-1)//中调　la 的频率
#define  M7       ((proport/988)-1)//中调　si 的频率

#define  H1       ((proport/1048)-1)//高调　do 的频率
#define  H2       ((proport/1176)-1)//高调　re 的频率
#define  H3       ((proport/1320)-1)//高调　mi 的频率
#define  H4       ((proport/1480)-1)//高调　fa 的频率
#define  H5       ((proport/1640)-1)//高调　sol的频率
#define  H6       ((proport/1760)-1)//高调　la 的频率
#define  H7       ((proport/1976)-1)//高调　si 的频率

#define  Z0       0//



/* 歌曲曲目定义 */
typedef enum {
    SONG_BIRTHDAY,  /* 歌曲 生日快乐 */
    SONG_TWO_TIGER, /* 歌曲 两只老虎 */
    SONG_ELOPE,     /* 歌曲 私奔 */
    SONG_MAX,
} ENUM_MUSIC_SONG_TYPEDEF;

/* 歌曲模式定义 */
typedef enum {
    MODE_ORDER,     /* 顺序播放模式 */
    MODE_SONGLE,    /* 单曲循环模式 */
    MODE_RANDOM,    /* 随机播放模式 */
} ENUM_MUSIC_MODE_TYPEDEF;

/* 音符 */
typedef struct {
    unsigned short frequency;   /* 音调 -- 表现形式为蜂鸣器频率 */
    unsigned char duration;     /* 节拍 -- 表现形式为重复次数 */
} STRUCT_MUSIC_NOTE_TYPEDEF;

/* 音谱 */
typedef struct BEEP_MUSIC{
    bool isPause;                       /* 暂停/恢复音乐播放标志位 true-暂停 false-恢复 */
    unsigned char volume;               /* 歌曲播放的音量大小 0-100 */
    unsigned char repeats;              /* 当前节拍 需要重复的次数 */
    unsigned char repeat_cnt;           /* 当前节拍 重复次数计数值 */
    unsigned short curr_tone;           /* 当前的音调 */
    unsigned short tone_cnt;            /* 当前音调所处的计数值 */
    
    unsigned short total_tone;          /* 总音调的个数 */
    uint8_t * song_title;             /* 歌曲名称 */
    STRUCT_MUSIC_NOTE_TYPEDEF *notes;   /* 歌曲音符表 */
    
    struct BEEP_MUSIC *pre_music;       /* 指向上一首歌曲 */
    struct BEEP_MUSIC *next_music;      /* 指向下一首歌曲 */
} STRUCT_BEEP_MUSIC_TYPEDEF;


//void                    beep_init(void);                                /* 无源蜂鸣器初始化 */
void                    beep_music_handler(void);                       /* 蜂鸣器音乐播放处理函数 定时执行 */
void                    music_init(void);                               /* 播放器初始化 */
void                    music_pause_playback(void);                     /* 暂停播放 */
void                    music_resume_playback(void);                    /* 恢复播放 */
void                    music_set_volume(unsigned char volume);         /* 设置音量大小 */
unsigned char           music_get_volume(void);                         /* 获取音量大小 */
void                    music_set_mode(ENUM_MUSIC_MODE_TYPEDEF mode);   /* 设置播放模式 */
ENUM_MUSIC_MODE_TYPEDEF music_get_mode(void);                           /* 获取播放模式 */
void                    music_switch_previous(void);                    /* 播放上一首 */
void                    music_switch_next(void);                        /* 播放下一首 */

#endif

