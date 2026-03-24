#include "jcon.h"
#include "delay.h"								    
//初始化
void J_Init(void)  //接口初始化
{ 
	GPIO_InitTypeDef  GPIO_InitStructure; 
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE); //APB2外设GPIO时钟使能  
	 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_3;				 // 端口配置
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;				 // 端口配置
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	LED=1; //高电平熄灭 低电平点亮
	BEEP=0; 
	JDQ=0; //高电平工作 低电平不工作
}


void REN_Init(void)  //接口初始化
{ 
	GPIO_InitTypeDef  GPIO_InitStructure; 
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); //APB2外设GPIO时钟使能  
	 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;				 //端口配置
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; 	 //下拉输入
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}


