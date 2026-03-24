#ifndef __ADCSENSOR_H
#define __ADCSENSOR_H
#include "sys.h" 
#include "stm32f10x.h"

#define SENSOR_READ_TIMES    10        // 定义ADC读取次数,读这么多次,然后取平均值

// ADC通道定义 - 只使用压力传感器对应的通道
#define ADC_CH1    1    // PA1 - 压力传感器

extern void Adc_Init(void);
extern u16 Get_Adc(u8 ch);

void Sensor_Init(void);                // 初始化ADC传感器
u16 PressureSensor_GetValue(void);        // 读取压力传感器值（百分比0-100）

#endif
