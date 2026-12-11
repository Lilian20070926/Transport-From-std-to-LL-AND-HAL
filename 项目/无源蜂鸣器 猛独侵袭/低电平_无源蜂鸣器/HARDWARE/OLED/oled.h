#ifndef __OLED_H
#define __OLED_H			  	 
#include "stm32f10x.h"                  // Device header

#define OLED_MODE 0
#define SIZE 8
#define XLevelL		0x00
#define XLevelH		0x10
#define Max_Column	128
#define Max_Row		64
#define	Brightness	0xFF 
#define X_WIDTH 	128
#define Y_WIDTH 	64	    						  
//-----------------OLED IIC端口定义----------------  					   

#define OLED_SCLK_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_8)//SCL
#define OLED_SCLK_Set() GPIO_SetBits(GPIOB,GPIO_Pin_8)

#define OLED_SDIN_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_9)//SDA
#define OLED_SDIN_Set() GPIO_SetBits(GPIOB,GPIO_Pin_9)

 		     
#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据

extern unsigned char OLED_GRAM[1024];

//OLED控制用函数
void OLED_WR_Byte(uint8_t dat,uint8_t cmd);  
void OLED_Display_On(void);
void OLED_Display_Off(void);	   							   		    
void OLED_IIC_Start(void);
void OLED_IIC_Stop(void);
void Write_IIC_Command(uint8_t IIC_Command);
void Write_IIC_Data(uint8_t IIC_Data);
void Write_IIC_Byte(uint8_t IIC_Byte);
void OLED_IIC_Wait_Ack(void);
void fill_picture(uint8_t fill_Data);

void OLED_Init(void);
void OLED_Clear(void);
void OLED_PClear(void);
void OLED_On(void); 
	
void OLED_ShowChar(uint8_t x,uint8_t y,uint8_t chr,uint8_t Char_Size);
void OLED_ShowNum(uint8_t x,uint8_t y,uint32_t num,uint8_t len,uint8_t size);
void OLED_ShowBinNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length,uint8_t size2);
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length,uint8_t size2);
void OLED_ShowSignedNum(uint8_t x, uint8_t y, int32_t Number, uint8_t Length,uint8_t size2);
void OLED_ShowString(uint8_t x,uint8_t y, uint8_t *p,uint8_t Char_Size);	 
void OLED_Set_Pos(uint8_t x, uint8_t y);
void OLED_ShowCHinese(uint8_t x,uint8_t y,uint8_t no);
void OLED_DrawBMP(uint8_t x0, uint8_t y0,uint8_t x1, uint8_t y1,uint8_t BMP[]);
void OLED_DrawBMP_Fast(const uint8_t BMP[]);
void OLED_DrawBMP_Fast2(const uint8_t BMP[]);
void OLED_P6x8Str(uint8_t x,uint8_t y,uint8_t ch[]);
void OLED_DrawPoint(uint8_t x,uint8_t y);
void OLED_DrawPoint2(uint8_t x,uint8_t y);
void OLED_ClearPoint(uint8_t x,uint8_t y);
void OLED_DrawLine(int x1, int y1, int x2,int y2);
void OLED_DrawCircle(uint8_t x,uint8_t y,uint8_t r);

#endif  
	 



