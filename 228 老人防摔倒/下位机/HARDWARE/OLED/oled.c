#include "oledfont.h"
#include "oled.h"

//C库
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

u8 OLED_GRAM[128][8];	
/*引脚初始化*/
void OLED_I2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

	OLED_GPIO_APBxClkCmd(OLED_GPIO_CLK, ENABLE);
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Pin = OLED_SCL_GPIO_PIN | OLED_SDA_GPIO_PIN;
 	GPIO_Init(OLED_SCL_GPIO_PORT,&GPIO_InitStructure);
	
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}

/**
  * @brief  I2C开始
  * @param  无
  * @retval 无
  */
void OLED_I2C_Start(void)
{
	OLED_W_SDA(1);
	OLED_W_SCL(1);
	OLED_W_SDA(0);
	OLED_W_SCL(0);
}

/**
  * @brief  I2C停止
  * @param  无
  * @retval 无
  */
void OLED_I2C_Stop(void)
{
	OLED_W_SDA(0);
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}

/**
  * @brief  I2C发送一个字节
  * @param  Byte 要发送的一个字节
  * @retval 无
  */
void OLED_I2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i++)
	{
		OLED_W_SDA(Byte & (0x80 >> i));
		OLED_W_SCL(1);
		OLED_W_SCL(0);
	}
	OLED_W_SCL(1);	//额外的一个时钟，不处理应答信号
	OLED_W_SCL(0);
}

/**
  * @brief  OLED写命令
  * @param  Command 要写入的命令
  * @retval 无
  */
void OLED_WriteCommand(uint8_t Command)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//从机地址
	OLED_I2C_SendByte(0x00);		//写命令
	OLED_I2C_SendByte(Command); 
	OLED_I2C_Stop();
}

/**
  * @brief  OLED写数据
  * @param  Data 要写入的数据
  * @retval 无
  */
void OLED_WriteData(uint8_t Data)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//从机地址
	OLED_I2C_SendByte(0x40);		//写数据
	OLED_I2C_SendByte(Data);
	OLED_I2C_Stop();
}

//更新显存到OLED	 
void OLED_Refresh_Gram(void)
{
	u8 i,n;		    
	for(i=0;i<8;i++)  
	{  
			OLED_WriteCommand(0xB0+i);					//设置Y位置
		    OLED_WriteCommand(0x00);			//设置X位置低4位
			OLED_WriteCommand(0x10);	//设置X位置高4位
			
		OLED_WriteData(0x00);              //每页的列偏移两个像素点
		OLED_WriteData(0x00);
		for(n=0;n<128;n++)
		{
			OLED_WriteData(OLED_GRAM[n][i]); 
		}
	}   
}

void OLED_Show_Image(const unsigned char *image)
{
	u8 i,n;		    
	for(i=0;i<8;i++)  
	{  
			OLED_WriteCommand(0xB0+(7-i));					//设置Y位置
		    OLED_WriteCommand(0x00);			//设置X位置低4位
			OLED_WriteCommand(0x10);	//设置X位置高4位
			
		OLED_WriteData(0x00);              //每页的列偏移两个像素点
		OLED_WriteData(0x00);
		for(n=0;n<128;n++)
		{
			OLED_WriteData(image[(n+(i*128))]); 
		}
	}   
}

//画点 
//x:0~127
//y:0~63
//t:1 填充 0,清空	      2-129			   
void OLED_DrawPoint(u8 x,u8 y,u8 t)
{
	u8 pos,bx,temp=0;
	if(x>127||y>63)
	{
		return;//超出范围了.
	}
	pos=7-y/8;
	bx=y%8;
	temp=1<<(7-bx);
	if(t)
	{
		OLED_GRAM[x][pos]|=temp;
	}
	else OLED_GRAM[x][pos]&=~temp;	    
}

//在起始位置显示一根线
//x:0~127
//y:0~63
//width: 线宽度 横向0-128 纵向0-64				 
//len：线长度 横向0-128 纵向0-64
//mode：0： 横向画线 1：纵向画线
void OLED_Show_Line(u8 x,u8 y,u8 width ,u8 len,u8 mode)
{
	u8 width_temp,len_temp;
	if(mode==0)
	{
		for(width_temp=0;width_temp<width;width_temp++)
		{
			for(len_temp=0;len_temp<len;len_temp++)
			{
				OLED_DrawPoint(x+len_temp,y+width_temp,1);
			}
		}
   }
   else if(mode==1)
   {
		for(len_temp=0;len_temp<len;len_temp++)
		{
			for(width_temp=0;width_temp<width;width_temp++)
			{
				OLED_DrawPoint(x+width_temp,y+len_temp,1);
			}
		}
   }
}
//画一个指定宽度的矩形边框
//x:矩形x起点
//y:矩形y起点
//x_end:矩形x终点
//y_end:矩形y终点
//width:矩形边框宽度
void OLED_Show_Rectangle(u8 x,u8 y,u8 len,u8 width,u8 border_width)
{
	if(x+len>127 || y+width>63)
		return;
	OLED_Show_Line(x,y,border_width,len,0);
	OLED_Show_Line(x,y+width-border_width,border_width,len,0);
	OLED_Show_Line(x,y+border_width,border_width,width-2*border_width,1);
	OLED_Show_Line(x+len-border_width,y+border_width,border_width,width-2*border_width,1);
}

//在指定位置显示一个字符,包括部分字符
//x:0~127
//y:0~63
//mode:0,反白显示;1,正常显示				 
//size:选择字体 12/16/24/32
void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 size,u8 mode)
{      			    
	u8 temp,t,t1;
	u8 y0=y;
	u8 csize=(size/8+((size%8)?1:0))*(size/2);		//得到字体一个字符对应点阵集所占的字节数
	chr=chr-' ';//得到偏移后的值		 
    for(t=0;t<csize;t++)
    {   
		 
		
		if(size==16)temp=asc2_1608[chr][t];	//调用1608字体
		else if(size==32)temp=asc2_3216[chr*64+t];	//调用3216字体
		else return;								//没有的字库
        for(t1=0;t1<8;t1++)
		{
			if(temp&0x80)OLED_DrawPoint(x,y,mode);
			else OLED_DrawPoint(x,y,!mode);
			temp<<=1;
			y++;
			if((y-y0)==size)
			{
				y=y0;
				x++;
				break;
			}
		}  	 
    }          
}
//m^n函数
u32 mypow(u8 m,u8 n)
{
	u32 result=1;	 
	while(n--)result*=m;    
	return result;
}	

//显示2个数字
//x,y :起点坐标	 
//len :数字的位数
//size:字体大小
//mode:模式	0,填充模式;1,叠加模式
//num:数值(0~4294967295);	 		  
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size)
{         	
	u8 t,temp;
	u8 enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/mypow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				OLED_ShowChar(x+(size/2)*t,y,' ',size,1);
				continue;
			}else enshow=1; 
		 	 
		}
	 	OLED_ShowChar(x+(size/2)*t,y,temp+'0',size,1); 
	}
} 
//显示字符串
//x,y:起点坐标  
//size:字体大小 
//*p:字符串起始地址 
void OLED_ShowString(u8 x,u8 y,const u8 *p,u8 size)
{	
    while((*p<='~')&&(*p>=' '))//判断是不是非法字符!
    {       
        if(x>(128-(size/2))){x=0;y+=size;}
        if(y>(64-size)){y=x=0;OLED_Clear();}
        OLED_ShowChar(x,y,*p,size,1);	 
        x+=size/2;
        p++;
    }  
	
}

 
void OLED_ShowPrintf(u8 x,u8 y,u8 size,char *fmt,...)
{	
  unsigned char UsartPrintfBuf[296];
	va_list ap;
	unsigned char *pStr = UsartPrintfBuf;
	
	va_start(ap, fmt);
	vsnprintf((char *)UsartPrintfBuf, sizeof(UsartPrintfBuf), fmt, ap);							//格式化
	va_end(ap);
	
	while(*pStr != 0)
	{
		if(x>(128-(size/2))){x=0;y+=size;}
        if(y>(64-size)){y=x=0;OLED_Clear();}
        OLED_ShowChar(x,y,*pStr,size,1);	 
        x+=size/2;
        pStr++;
	}
}


void OLED_ShowPrintfed(u8 x,u8 y,u8 size,char *fmt,...)
{
	unsigned char UsartPrintfBuf[296];
	va_list ap;
	unsigned char *pStr = UsartPrintfBuf;
	
	va_start(ap, fmt);
	vsnprintf((char *)UsartPrintfBuf, sizeof(UsartPrintfBuf), fmt, ap);							//格式化
	va_end(ap);
	
	while(*pStr != 0)
	{
		if(x>(128-(size/2))){x=0;y+=size;}
        if(y>(64-size)){y=x=0;OLED_Clear();}
        OLED_ShowChar(x,y,*pStr,size,0);	 
        x+=size/2;
        pStr++;
	}
}


//清屏函数,清完屏,整个屏幕是黑色的!和没点亮一样!!!	  
void OLED_Clear(void)  
{  
	u8 i,n;  
	for(i=0;i<8;i++)
	{
		for(n=0;n<128;n++)
		{
			OLED_GRAM[n][i]=0X00;  
		}
	}
	//OLED_Refresh_Gram();//更新显示
}
//显示汉字
//x,y:起点坐标 
//num:字库中位数
//size:字体高度 
//mode:模式	0,填充模式;1,叠加模式
void OLED_ShowChinese(u8 x,u8 y,u8 num,u8 size,u8 mode)
{      			    
	u8 temp,t,t1;
	u8 y0=y;
	u8 csize=32;		//得到字体一个字符对应点阵集所占的字节数	 
    for(t=0;t<csize;t++)
    {   
		if(size==16)temp=Oled_Chinese[num][t];	//调用1608字体
		else return;								//没有的字库
        for(t1=0;t1<8;t1++)
		{
			if(temp&0x80)OLED_DrawPoint(x,y,mode);
			else OLED_DrawPoint(x,y,!mode);
			temp<<=1;
			y++;
			if((y-y0)==size)
			{
				y=y0;
				x++;
				break;
			}
		}  	 
    }          
}

/**
  * @brief  OLED初始化
  * @param  无
  * @retval 无
  */
void OLED_Init(void)
{
	uint32_t i, j;
	
	for (i = 0; i < 1000; i++)			//上电延时
	{
		for (j = 0; j < 1000; j++);
	}
	
	OLED_I2C_Init();			//端口初始化
	
	OLED_WriteCommand(0xAE);	//关闭显示
	
	OLED_WriteCommand(0x20);	//设置显示时钟分频比/振荡器频率
	OLED_WriteCommand(0x10);
	
	OLED_WriteCommand(0xb0);	//设置多路复用率
	OLED_WriteCommand(0xc0);
	
	OLED_WriteCommand(0x00);	//设置显示偏移
	OLED_WriteCommand(0x10);
	
	OLED_WriteCommand(0x40);	//设置显示开始行
	
	OLED_WriteCommand(0x81);	//设置左右方向，0xA1正常 0xA0左右反置
	
	OLED_WriteCommand(0xff);	//设置上下方向，0xC8正常 0xC0上下反置

	OLED_WriteCommand(0xa1);	//设置COM引脚硬件配置
	OLED_WriteCommand(0xa6);
	
	OLED_WriteCommand(0xa8);	//设置对比度控制
	OLED_WriteCommand(0x3f);

	OLED_WriteCommand(0xa4);	//设置预充电周期
	OLED_WriteCommand(0xd3);

	OLED_WriteCommand(0x00);	//设置VCOMH取消选择级别
	OLED_WriteCommand(0xd5);

	OLED_WriteCommand(0xf0);	//设置整个显示打开/关闭

	OLED_WriteCommand(0xd9);	//设置正常/倒转显示

	OLED_WriteCommand(0x22);	//设置充电泵
	OLED_WriteCommand(0xda);

	OLED_WriteCommand(0x12);	//开启显示
    OLED_WriteCommand(0xdb);	//设置整个显示打开/关闭

	OLED_WriteCommand(0x20);	//设置正常/倒转显示

	OLED_WriteCommand(0x8d);	//设置充电泵
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xaf);	//开启显示
		
	OLED_Clear();				//OLED清屏
	
	OLED_Refresh_Gram();
}

