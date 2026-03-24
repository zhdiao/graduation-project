#ifndef __OLED_H
#define __OLED_H
#include "stm32f10x.h"



//修改这里的接口
#define  OLED_GPIO_CLK           (RCC_APB2Periph_GPIOB)
#define  OLED_GPIO_APBxClkCmd    RCC_APB2PeriphClockCmd
    
#define  OLED_SCL_GPIO_PORT       GPIOB   
#define  OLED_SCL_GPIO_PIN        GPIO_Pin_0
#define  OLED_SDA_GPIO_PORT       GPIOB
#define  OLED_SDA_GPIO_PIN        GPIO_Pin_1


/*引脚配置*/
#define OLED_W_SCL(x)		GPIO_WriteBit(OLED_SCL_GPIO_PORT, OLED_SCL_GPIO_PIN, (BitAction)(x))
#define OLED_W_SDA(x)		GPIO_WriteBit(OLED_SDA_GPIO_PORT, OLED_SDA_GPIO_PIN, (BitAction)(x))

void OLED_Init(void);//OLED初始化
void OLED_Clear(void);//清屏
void OLED_Refresh_Gram(void);//更新显存到OLED
void OLED_WriteData(uint8_t Data);//OLED写数据
void OLED_WriteCommand(uint8_t Command);//OLED写命令
void OLED_DrawPoint(u8 x,u8 y,u8 t);//画点
void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 size,u8 mode);//oled显示字符
void OLED_ShowString(u8 x,u8 y,const u8 *p,u8 size);//oled显示字符串
void OLED_ShowPrintf(u8 x,u8 y,u8 size,char *fmt,...);
void OLED_ShowPrintfed(u8 x,u8 y,u8 size,char *fmt,...);
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size);//oled显示数字
u32 mypow(u8 m,u8 n);//m^n函数
void OLED_ShowChinese(u8 x,u8 y,u8 num,u8 size,u8 mode);
void OLED_Show_Image(const unsigned char *image);
void OLED_Show_Line(u8 x,u8 y,u8 width ,u8 len,u8 mode);
void OLED_Show_Rectangle(u8 x,u8 y,u8 len,u8 width,u8 border_width);
#endif

