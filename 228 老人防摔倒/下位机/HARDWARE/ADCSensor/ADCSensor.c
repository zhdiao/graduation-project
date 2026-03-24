#include "ADCSensor.h"
#include "delay.h"

// 初始化压力传感器引脚
void Sensor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); // 使能PORTA时钟
    
    // 初始化PA1(压力传感器)为模拟输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;        // 模拟输入引脚
    GPIO_Init(GPIOA, &GPIO_InitStructure);    
    Adc_Init();
}

// 专用函数：读取压力传感器值（压力百分比）
u16 PressureSensor_GetValue(void)
{
    u16 adc_value;
    u32 temp_val = 0;
    u8 t;
    
    // 读取多次取平均值
    for(t = 0; t < SENSOR_READ_TIMES; t++)
    {
        temp_val += Get_Adc(ADC_CH1);    // 读取ADC值
        delay_ms(5);
    }
    temp_val /= SENSOR_READ_TIMES;  // 得到平均值
    
    adc_value = (u16)temp_val;
    
    // 压力传感器：压力越大，ADC值越大
    // 直接转换为百分比（不需要反转）
    u32 percentage = (u32)adc_value * 100 / 4095;
    
    // 限制在0-100范围内
    if(percentage > 100) percentage = 100;
    
    return (u16)percentage;
}
