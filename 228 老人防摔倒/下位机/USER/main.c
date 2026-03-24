////网络协议层头文件
#include "onenet.h"                

////网络设备头文件
#include "esp8266.h"

////外围模块头文件
#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "key.h"
#include "jcon.h"
#include "oled.h"
#include "mpu6050.h"
#include "max30102.h"
#include "ds1302.h"
//C库
#include <string.h>
#include <stdio.h>
#define LED_DURATION 1000 //定义计数次数
#define ESP8266_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n"    //云平台访问API接口

int BLUTime=0;											//蓝牙发送时间间隔变量
u16 BLUData;												//蓝牙接收数据

extern u8 dis_hr,dis_spo2;					//心率血氧初始值
u8 heart,spo2;											//心率血氧稳定值
int step_cnt;												//步数
int step_H=20;											//步数上限	
u8 fallFlag;												//摔倒标志位
u8 warrFlag;												//报警标志位

u8 keyValue;												//按键变量

int main(void)
{	
	unsigned short timeCount = 0;	//发送间隔变量
	unsigned char *dataPtr = NULL;
	
	delay_init();	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); 	   //设置NVIC中断分组2:2位抢占优先级，2位响应优先级
	
	OLED_Init();
	OLED_Clear();
	OLED_Refresh_Gram();
	
	KEY_Init();						//按键初始化
	MPU_Init();						//MPU6050初始化
	max30102_init();			//心率血氧初始化
	DS1302_GPIO_Init();		//时钟模块初始化
//	DS1302_Init();				//初始化时间
	
	Usart2_Init(9600);		//蓝牙串口初始化
	
	OLED_Clear();
	OLED_ShowPrintf(0,0,16,"WIFI...");
	OLED_Refresh_Gram();
	Usart1_Init(115200);       //WIFI通信串口初始化
	ESP8266_Init();            //连接WIFI
	while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))    //登录onenet
	delay_ms(500);
	while(OneNet_DevLink())			                          //接入OneNET
	{
		ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT");
		delay_ms(500);
	}
	OneNET_Subscribe();        //订阅云端 接收数据
	OLED_Clear();
	OLED_ShowPrintf(0,0,16,"WIFI SUC");
	OLED_Refresh_Gram();
	
	
	while(1)
	{
		keyValue=KEY_Scan(0);					//扫描按键
		max30102_scan();							//采集心率血氧
		if(dis_hr!=0&&dis_spo2!=0)
		{heart=dis_hr;spo2=dis_spo2;}
		get_step(&step_cnt);					//读取步数
		fallFlag=get_fall();					//监测是否摔倒
		DS1302_read_realTime();				//读取时间
		
		if(keyValue==1)								//报警按键
			warrFlag^=1;
		
		OLED_Clear();
		OLED_ShowString(0,0,(u8*)"TIME:",16);
		OLED_ShowNum(40,0,TimeData.hour,2,16);
		OLED_ShowString(60,0,(u8*)":",16);
		OLED_ShowNum(70,0,TimeData.minute,2,16);
		OLED_ShowString(90,0,(u8*)":",16);
		OLED_ShowNum(100,0,TimeData.second,2,16);
		
		OLED_ShowString(0,16,(u8*)"XL:",16);
		OLED_ShowNum(30,16,heart,3,16);
		OLED_ShowString(70,16,(u8*)"XY:",16);
		OLED_ShowNum(100,16,spo2,3,16);
		
		OLED_ShowString(0,32,(u8*)"STEP:",16);
		OLED_ShowNum(40,32,step_cnt,4,16);
		OLED_ShowString(80,32,(u8*)"/",16);
		OLED_ShowNum(90,32,step_H,4,16);
		
		OLED_ShowString(0,48,(u8*)"FALL:",16);
		OLED_ShowNum(40,48,fallFlag,1,16);
		OLED_ShowString(70,48,(u8*)"WARR:",16);
		OLED_ShowNum(110,48,warrFlag,1,16);
		OLED_Refresh_Gram();
		
		//====================蓝牙部分开始====================//
		switch(BLUData)
		{
			case 'A':
				step_H++;
				break;
			case 'B':
				step_H--;
				break;
		}
		BLUData=0;
		if(++BLUTime>=90)
		{
			UsartPrintf(USART2,"心率:%d 血氧:%d\r\n",heart,spo2);
			UsartPrintf(USART2,"步数:%d 步数上限:%d\r\n",step_cnt,step_H);
			UsartPrintf(USART2,"是否摔倒:%d 是否触发一键报警:%d\r\n",fallFlag,warrFlag);
			BLUTime=0;
		}
		//====================蓝牙部分结束====================//
		
		//====================云平台部分开始====================//
		
		if(++timeCount >= 50)									//发送间隔5s   发送数据到云平台
		{
			OneNet_SendData();									//发送数据
			timeCount = 0;
			ESP8266_Clear();             //清除ESP8266缓存
		}
		
		//解析接收来自云平台的数据
		dataPtr = ESP8266_GetIPD(0);
		if(dataPtr != NULL)
		{
			OneNet_RevPro(dataPtr);
		}
		
		//====================云平台部分结束====================//
		
		delay_ms(5);
	}
}

//串口2中断
void USART2_IRQHandler(void)
{
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        BLUData = USART_ReceiveData(USART2);
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}


