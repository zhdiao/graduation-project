#ifndef _ONENET_H_
#define _ONENET_H_

#include "stm32f10x.h"


_Bool OneNET_RegisterDevice(void);

_Bool OneNet_DevLink(void);

void OneNet_SendData(void);

void OneNET_Subscribe(void);

void OneNet_RevPro(unsigned char *cmd);

extern u8 heart,spo2;											//心率血氧稳定值 x1 o1
extern int step_cnt;											//步数 b1
extern int step_H;											  //步数上限 b2	
extern u8 fallFlag;												//摔倒标志位 f1
extern u8 warrFlag;												//报警标志位 w1

#endif
