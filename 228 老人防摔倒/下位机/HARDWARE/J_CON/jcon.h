#ifndef __JCON_H
#define __JCON_H	 
#include "sys.h"

#define LED   PAout(8)
#define JDQ   PAout(3)
#define BEEP   PBout(15)

#define REN   PAin(2)

void J_Init(void);
void REN_Init(void);  //接口初始化
#endif
