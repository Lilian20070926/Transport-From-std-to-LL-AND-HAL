#include "stm32f10x.h"  // Device header
#include "oled.h"
#include "oledfont.h"  	 
#include "Delay.h"
 /**********************************************
//OLED的显存
//存放格式如下.
//[0]0 1 2 3 ... 127	
//[1]0 1 2 3 ... 127	
//[2]0 1 2 3 ... 127	
//[3]0 1 2 3 ... 127	
//[4]0 1 2 3 ... 127	
//[5]0 1 2 3 ... 127	
//[6]0 1 2 3 ... 127	
//[7]0 1 2 3 ... 127 
**********************************************/               	
uint8_t OLED_GRAM[1024];
/**********************************************
IIC Start
**********************************************/
void OLED_IIC_Start()
{

	OLED_SCLK_Set() ;
	OLED_SDIN_Set();
	OLED_SDIN_Clr();
	OLED_SCLK_Clr();
}

/**********************************************
IIC Stop
**********************************************/
void OLED_IIC_Stop()
{
	OLED_SCLK_Set() ;
//OLED_SCLK_Clr();
	OLED_SDIN_Clr();
	OLED_SDIN_Set();
	
}


void OLED_IIC_Wait_Ack()
{

	//GPIOB->CRH &= 0XFFF0FFFF;	//设置PB12为上拉输入模式
	//GPIOB->CRH |= 0x00080000;
//	OLED_SDA = 1;
//	delay_us(1);
	//OLED_SCL = 1;
	//delay_us(50000);
/*	while(1)
	{
		if(!OLED_SDA)				//判断是否接收到OLED 应答信号
		{
			//GPIOB->CRH &= 0XFFF0FFFF;	//设置PB12为通用推免输出模式
			//GPIOB->CRH |= 0x00030000;
			return;
		}
	}
*/
	OLED_SCLK_Set() ;
	OLED_SCLK_Clr();
}
/**********************************************
// IIC Write byte
**********************************************/

void Write_IIC_Byte(uint8_t IIC_Byte)
{
	uint8_t i;
	uint8_t m,da;
	da=IIC_Byte;
	OLED_SCLK_Clr();
	for(i=0;i<8;i++)		
	{
		m=da;
		//OLED_SCLK_Clr();
		m=m&0x80;
		if(m==0x80){
		OLED_SDIN_Set();
		}else OLED_SDIN_Clr();
		da=da<<1;
		OLED_SCLK_Set();
		OLED_SCLK_Clr();
		}
}
/**********************************************
// IIC Write Command命令
**********************************************/
void Write_IIC_Command(uint8_t IIC_Command)
{
   OLED_IIC_Start();
   Write_IIC_Byte(0x78);            //Slave address,SA0=0
   OLED_IIC_Wait_Ack();	
   Write_IIC_Byte(0x00);			//write command
	 OLED_IIC_Wait_Ack();	
   Write_IIC_Byte(IIC_Command); 
	 OLED_IIC_Wait_Ack();	
   OLED_IIC_Stop();
}
/**********************************************
// IIC Write Data
**********************************************/
void Write_IIC_Data(uint8_t IIC_Data)
{
   OLED_IIC_Start();
   Write_IIC_Byte(0x78);			//D/C#=0; R/W#=0
   OLED_IIC_Wait_Ack();	
   Write_IIC_Byte(0x40);			//write data
	 OLED_IIC_Wait_Ack();	
   Write_IIC_Byte(IIC_Data);
	 OLED_IIC_Wait_Ack();	
   OLED_IIC_Stop();
}

void OLED_WR_Byte(uint8_t dat,uint8_t cmd)
{
	if(cmd){
	  Write_IIC_Data(dat);
  }else{
    Write_IIC_Command(dat);	
	}
}
/********************************************
初始化SSD1306	
GPIOB_8//SCL
GPIOB_9//SDA
********************************************/				    
void OLED_Init(void)
{ 	
 	GPIO_InitTypeDef  GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	 //使能B端口时钟
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_9;	 
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//速度50MHz
 	GPIO_Init(GPIOB, &GPIO_InitStructure);	  //初始化GPIOB8,9
 	GPIO_SetBits(GPIOB,GPIO_Pin_8|GPIO_Pin_9);	

	Delay_ms(800);
	OLED_WR_Byte(0xAE,OLED_CMD);//--显示off
	OLED_WR_Byte(0x00,OLED_CMD);//---设置低列地址
	OLED_WR_Byte(0x10,OLED_CMD);//---设置高列地址
	OLED_WR_Byte(0x40,OLED_CMD);//--设置起始行地址
	OLED_WR_Byte(0xB0,OLED_CMD);//--设置页面地址
	OLED_WR_Byte(0x81,OLED_CMD); // 合同控制
	OLED_WR_Byte(0xFF,OLED_CMD);//--128   
	OLED_WR_Byte(0xA1,OLED_CMD);//设置段重映射
	OLED_WR_Byte(0xA6,OLED_CMD);//--normal / reverse
	OLED_WR_Byte(0xA8,OLED_CMD);//--设置多路复用比(1到64)
	OLED_WR_Byte(0x3F,OLED_CMD);//——1/32 duty
	OLED_WR_Byte(0xC8,OLED_CMD);//Com扫描方向
	OLED_WR_Byte(0xD3,OLED_CMD);//设置显示偏移量
	OLED_WR_Byte(0x00,OLED_CMD);//
	
	OLED_WR_Byte(0xD5,OLED_CMD);//设置osc划分
	OLED_WR_Byte(0x80,OLED_CMD);//
	
	OLED_WR_Byte(0xD8,OLED_CMD);//设置区域颜色模式关闭
	OLED_WR_Byte(0x05,OLED_CMD);//
	
	OLED_WR_Byte(0xD9,OLED_CMD);//设置预充周期
	OLED_WR_Byte(0xF1,OLED_CMD);//
	
	OLED_WR_Byte(0xDA,OLED_CMD);//设置com引脚配置
	OLED_WR_Byte(0x12,OLED_CMD);//
	
	OLED_WR_Byte(0xDB,OLED_CMD);//设置Vcomh
	OLED_WR_Byte(0x30,OLED_CMD);//
	
	OLED_WR_Byte(0x8D,OLED_CMD);//设置使能
	OLED_WR_Byte(0x14,OLED_CMD);//
	
	OLED_WR_Byte(0xAF,OLED_CMD);//打开oled面板
}  
/********************************************
填满图片
********************************************/
void fill_picture(uint8_t fill_Data)
{
	uint8_t m,n;
	for(m=0;m<8;m++)
	{
		OLED_WR_Byte(0xb0+m,0);		//page0-page1
		OLED_WR_Byte(0x00,0);		//low column start address
		OLED_WR_Byte(0x10,0);		//high column start address
		for(n=0;n<128;n++)
			{
				OLED_WR_Byte(fill_Data,1);
			}
	}
}
/********************************************
光标 坐标设置
********************************************/
void OLED_Set_Pos(uint8_t x, uint8_t y) 
{ 	OLED_WR_Byte(0xb0+y,OLED_CMD);
	  OLED_WR_Byte(((x&0xf0)>>4)|0x10,OLED_CMD);
	  OLED_WR_Byte((x&0x0f),OLED_CMD); 
}   	   
/********************************************
开启OLED显示
********************************************/
void OLED_Display_On(void)
{
	OLED_WR_Byte(0X8D,OLED_CMD);  //SET DCDC命令
	OLED_WR_Byte(0X14,OLED_CMD);  //DCDC ON
	OLED_WR_Byte(0XAF,OLED_CMD);  //DISPLAY ON
}
/********************************************
关闭OLED显示 
********************************************/
void OLED_Display_Off(void)
{
	OLED_WR_Byte(0X8D,OLED_CMD);  //SET DCDC命令
	OLED_WR_Byte(0X10,OLED_CMD);  //DCDC OFF
	OLED_WR_Byte(0XAE,OLED_CMD);  //DISPLAY OFF
}		   			 
/********************************************
清屏函数
********************************************/ 
void OLED_Clear(void)  
{  
	u8 i,n;		    
	for(i=0;i<8;i++)  
	{  
		OLED_WR_Byte (0xb0+i,OLED_CMD);    //设置页地址（0~7）
		OLED_WR_Byte (0x00,OLED_CMD);      //设置显示位置—列低地址
		OLED_WR_Byte (0x10,OLED_CMD);      //设置显示位置—列高地址   
		for(n=0;n<128;n++)OLED_WR_Byte(0,OLED_DATA); 
	} //更新显示
}
/********************************************
清屏函数—清楚显示的点
********************************************/ 
void OLED_PClear(void)
{ 
	uint16_t x;
	for(x=0;x<1024;x++)
	{
		OLED_GRAM[x]=0x00;
	}
	 OLED_DrawBMP(0, 0,128, 8,OLED_GRAM); 
 }

void OLED_On(void)  
{  
	uint8_t i,n;		    
	for(i=0;i<8;i++)  
	{  
		OLED_WR_Byte (0xb0+i,OLED_CMD);    //设置页地址（0~7）
		OLED_WR_Byte (0x00,OLED_CMD);      //设置显示位置—列低地址
		OLED_WR_Byte (0x10,OLED_CMD);      //设置显示位置—列高地址   
		for(n=0;n<128;n++)OLED_WR_Byte(1,OLED_DATA); 
	} //更新显示
}
/********************************************
在指定位置显示一个字符,包括部分字符
//x:0~127
//y:0~63
//char:内容			 
//size:选择字体 16/12 
********************************************/ 
void OLED_ShowChar(uint8_t x,uint8_t y,uint8_t chr,uint8_t Char_Size)
{      	
	uint8_t c=0,i=0;	
	c=chr-' ';//得到偏移后的值			
	if(x>Max_Column-1){x=0;y=y+2;}
	if(Char_Size ==16){
		OLED_Set_Pos(x,y);	
		for(i=0;i<8;i++)
		OLED_WR_Byte(F8X16[c*16+i],OLED_DATA);
		OLED_Set_Pos(x,y+1);
		for(i=0;i<8;i++)
		OLED_WR_Byte(F8X16[c*16+i+8],OLED_DATA);
	}else{	
		OLED_Set_Pos(x,y);
		for(i=0;i<6;i++)
		OLED_WR_Byte(F6x8[c][i],OLED_DATA);			
	}
}

/********************************************
m^n函数
返回计算结果
********************************************/ 
uint32_t oled_pow(uint8_t m,uint8_t n)
{
	uint32_t result=1;	 
	while(n--)result*=m;    
	return result;
}				  
/********************************************
显示数字
x,y :起点坐标	 
len :数字的位数
size:字体大小
num:数值(0~4294967295);	
********************************************/ 
void OLED_ShowNum(uint8_t x,uint8_t y,uint32_t num,uint8_t len,uint8_t size2)
{         	
	uint8_t t,temp;
	uint8_t enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/oled_pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				OLED_ShowChar(x+(size2/2)*t,y,' ',size2);
				continue;
			}else enshow=1; 
		 	 
		}
	 	OLED_ShowChar(x+(size2/2)*t,y,temp+'0',size2); 
	}
} 
/********************************************
显示数字正负
x,y :起点坐标	 
len :数字的位数
size:字体大小
num:数值(-2147483648~2147483647);	
********************************************/ 
void OLED_ShowSignedNum(uint8_t x, uint8_t y, int32_t Number, uint8_t Length,uint8_t size2)
{
	uint8_t i;
	uint32_t Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(x, y,'+',size2);
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(x, y,'-',size2);
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(x+ i*(size2/2) + 8, y ,Number1 / oled_pow(10, Length - i - 1) % 10 + '0',size2);
	}
}
/********************************************
显示数字十六进制
x,y :起点坐标	 
len :数字的位数
size:字体大小
num:数值(0~0xFFFFFFFF);	
********************************************/ 
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length,uint8_t size2)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)							
	{
		SingleNumber = Number / oled_pow(16, Length - i - 1) % 16;
		if (SingleNumber < 10)
		{
			OLED_ShowChar(x, y + i, SingleNumber + '0',size2);
		}
		else
		{
			OLED_ShowChar(x, y + i, SingleNumber - 10 + 'A',size2);
		}
	}
}
/********************************************
显示数字二进制
x,y :起点坐标	 
len :数字的位数
size:字体大小
num:数值(0~1111 1111 1111 1111);	
********************************************/ 
void OLED_ShowBinNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length,uint8_t size2)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(x, y + i, Number / oled_pow(2, Length - i - 1) % 2 + '0',size2);
	}
}
/********************************************
显示一个字符串
x,y :起点坐标	 
size:字体大小
*char:内容
********************************************/ 
void OLED_ShowString(uint8_t x,uint8_t y,uint8_t *chr,uint8_t Char_Size)
{
	uint8_t j=0;
	while (chr[j]!='\0')
	{		OLED_ShowChar(x,y,chr[j],Char_Size);
			x+=8;
			if(x>120){
			x=0;y+=2;
			}
			j++;
	}
}
/********************************************
显示汉字
x,y :起点坐标	 
size:字体大小
no:字库编号
********************************************/ 
void OLED_ShowCHinese(uint8_t x,uint8_t y,uint8_t no)
{      			    
	  uint8_t t,adder=0;
	  OLED_Set_Pos(x,y);	
    for(t=0;t<16;t++)
		{
				OLED_WR_Byte(Hzk[2*no][t],OLED_DATA);
				adder+=1;
     }	
		OLED_Set_Pos(x,y+1);	
    for(t=0;t<16;t++)
			{	
				OLED_WR_Byte(Hzk[2*no+1][t],OLED_DATA);
				adder+=1;
      }					
}
/********************************************
显示BMP图片
起始点坐标(x0,y0)，结束点坐标(x1,y1)  
BMP[]：图片数组
********************************************/ 
void OLED_DrawBMP(uint8_t x0, uint8_t y0,uint8_t x1, uint8_t y1,uint8_t BMP[])
{ 	
	  uint16_t j=0;
	  uint8_t x,y; 
		if(y1%8==0) y=y1/8;      
		else y=y1/8+1;
		for(y=y0;y<y1;y++)
		{
			OLED_Set_Pos(x0,y);
			for(x=x0;x<x1;x++)
				{      
					OLED_WR_Byte(BMP[j++],OLED_DATA);	    	
				}
		}
} 




/********************************************
快速绘制图像
大小：128*64
BMP[]：图片数组
********************************************/ 
void OLED_DrawBMP_Fast(const uint8_t BMP[])
{
	uint16_t j = 0;
	uint8_t x, y;
	for (y = 0; y < 8; y++)
	{
		OLED_Set_Pos(0, y);
		OLED_IIC_Start();
		Write_IIC_Byte(0x78);
		OLED_IIC_Wait_Ack();
		Write_IIC_Byte(0x40);
		OLED_IIC_Wait_Ack();
		for (x = 0; x < 128; x++)
		{
			Write_IIC_Byte(BMP[j++]);
			OLED_IIC_Wait_Ack();
		}
		OLED_IIC_Stop();
	}
}
/********************************************
快速绘制图像-功能改造
大小：128*48
y值控制
BMP[]：图片数组
********************************************/ 
void OLED_DrawBMP_Fast2(const uint8_t BMP[])
{
	unsigned int j = 0;
	unsigned char x, y;

	for (y = 0; y < 6; y++)
	{
		OLED_Set_Pos(0, y);
		OLED_IIC_Start();
		Write_IIC_Byte(0x78);
		OLED_IIC_Wait_Ack();
		Write_IIC_Byte(0x40);
		OLED_IIC_Wait_Ack();
		for (x = 0; x < 128; x++)
		{
			Write_IIC_Byte(BMP[j++]);
			OLED_IIC_Wait_Ack();
		}
		OLED_IIC_Stop();
	}
}

/********************************************
显示6*8一组标准ASCII字符串	
显示的坐标（x,y）
y为页范围0～7
ch[]：字符数组
********************************************/ 
void OLED_P6x8Str(uint8_t x,uint8_t y,uint8_t ch[])
{
	uint8_t c=0,i=0,j=0;
	while (ch[j]!='\0')
	{
		c =ch[j]-32;
		if(x>126){x=0;y++;}
		OLED_Set_Pos(x,y);
		for(i=0;i<6;i++)
		Write_IIC_Data(F6x8[c][i]);
		x+=6;
		j++;
	}
}
/********************************************
画点-记录数据统一画
x:0~127
y:0~63
********************************************/ 
void OLED_DrawPoint(uint8_t x,uint8_t y)
{
	uint8_t n,m;
	//OLED_Clear();
	n=y/8;
	m=y%8;
	OLED_GRAM[n*128+x]|=0x01<<m;
 //OLED_DrawBMP(0, 0,128, 8,OLED_GRAM);//使用时需要后加此函数刷新
}
/********************************************
画点-功能改造只画0-128,0-48
x:0~127
y:0~47
********************************************/ 
void OLED_DrawPoint2(uint8_t x,uint8_t y)
{
	uint8_t n,m;
 //OLED_Clear();
	n=y/8;
	m=y%8;
	OLED_GRAM[n*128+x]|=0x01<<m;
	OLED_DrawBMP_Fast2(OLED_GRAM);
}
/********************************************
清除一个点
x:0~127
y:0~63
********************************************/ 
void OLED_ClearPoint(uint8_t x,uint8_t y)
{	
	uint8_t n,m;
	n=y/8;
	m=y%8;
	OLED_GRAM[n*128+x]&=~(0x01<<m);
	OLED_DrawBMP_Fast2(OLED_GRAM);
	//OLED_DrawBMP(0, 0,128, 8,OLED_GRAM);
}
/********************************************
画线
起始点坐标(x0,y0)，结束点坐标(x1,y1) 
********************************************/ 
void OLED_DrawLine(int x1, int y1, int x2,int y2)
{
	uint8_t i,k,k1,k2;
	if((x1<0)||(x2>128)||(y1<0)||(y2>64)||(x1>x2)||(y1>y2)) return;
	if(x1==x2)    //画竖线
	{
			for(i=0;i<(y2-y1);i++)
			{
				OLED_DrawPoint(x1,y1+i);
			}
  }
	else if(y1==y2)   //画横线
	{
			for(i=0;i<(x2-x1);i++)
			{
				OLED_DrawPoint(x1+i,y1);
			}
  }
	else      //画斜线
	{
		k1=y2-y1;
		k2=x2-x1;
		k=k1*10/k2;
		for(i=0;i<(x2-x1);i++)
			{
			  OLED_DrawPoint(x1+i,y1+i*k/10);
			}
	}
	// OLED_DrawBMP(0, 0,128, 8,OLED_GRAM);//打开后增加一个点画一下
}
/********************************************
画圆
x,y:圆心坐标
r:圆的半径
********************************************/ 
void OLED_DrawCircle(uint8_t x,uint8_t y,uint8_t r)
{
	  uint16_t a, b,num;
    a = 0;
    b = r;
    while(2 * b * b >= r * r)      
    {
        OLED_DrawPoint(x + a, y - b);
        OLED_DrawPoint(x - a, y - b);
        OLED_DrawPoint(x - a, y + b);
        OLED_DrawPoint(x + a, y + b);
 
        OLED_DrawPoint(x + b, y + a);
        OLED_DrawPoint(x + b, y - a);
        OLED_DrawPoint(x - b, y - a);
        OLED_DrawPoint(x - b, y + a);
        
        a++;
        num = (a * a + b * b) - r*r;//计算画的点离圆心的距离
        if(num > 0)
        {
            b--;
            a--;
        }
    }
}

/*
//void OLED_ToDrawLine(unsigned int x1, unsigned int y1, unsigned int x2,unsigned int y2)
//{
//	unsigned int t; 
//	int xerr=0,yerr=0,delta_x,delta_y,distance; 
//	int incx,incy,uRow,uCol; 
//	delta_x=x2-x1; //计算坐标增量 
//	delta_y=y2-y1; 
//	uRow=x1; 
//	uCol=y1; 
//	if(delta_x>0)incx=1; //设置单步方向 
//	else if(delta_x==0)incx=0;//垂直线 
//	else {incx=-1;delta_x=-delta_x;} 
//	if(delta_y>0)incy=1; 
//	else if(delta_y==0)incy=0;//水平线 
//	else{incy=-1;delta_y=-delta_y;} 
//	if( delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
//	else distance=delta_y; 
//	for(t=0;t<=distance+1;t++ )//画线输出 
//	{  
//		OLED_ClearPoint(uRow,uCol);//画点 
//		xerr+=delta_x ; 
//		yerr+=delta_y ; 
//		if(xerr>distance) 
//		{ 
//			xerr-=distance; 
//			uRow+=incx; 
//		} 
//		if(yerr>distance) 
//		{ 
//			yerr-=distance; 
//			uCol+=incy; 
//		} 
//	}  
//}
*/





