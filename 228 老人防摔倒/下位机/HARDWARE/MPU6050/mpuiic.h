#ifndef __MPUIIC_H
#define __MPUIIC_H
#include "sys.h"
 	   		   
//修改这里的接口
#define  MPU6050_GPIO_CLK           (RCC_APB2Periph_GPIOB)
#define  MPU6050_GPIO_APBxClkCmd    RCC_APB2PeriphClockCmd
    
#define  MPU6050_SCL_GPIO_PORT       GPIOB   
#define  MPU6050_SCL_GPIO_PIN        GPIO_Pin_6
#define  MPU6050_SDA_GPIO_PORT       GPIOB
#define  MPU6050_SDA_GPIO_PIN        GPIO_Pin_7
//修改结束  去mpu6050.c文件最后复制初始化函数和使用函数


/*IO口操作*/
#define MPU_IIC_SCL(x)	GPIO_WriteBit(MPU6050_SCL_GPIO_PORT, MPU6050_SCL_GPIO_PIN, (BitAction)(x))
#define MPU_IIC_SDA(x)	GPIO_WriteBit(MPU6050_SDA_GPIO_PORT, MPU6050_SDA_GPIO_PIN, (BitAction)(x))
#define MPU_READ_SDA    GPIO_ReadInputDataBit(MPU6050_SDA_GPIO_PORT,MPU6050_SDA_GPIO_PIN)

void MPU_SDA_OUT(void); 
void MPU_SDA_IN(void);     //sda线输入
//IIC所有操作函数
void MPU_IIC_Delay(void);				//MPU IIC延时函数
void MPU_IIC_Init(void);                //初始化IIC的IO口				 
void MPU_IIC_Start(void);				//发送IIC开始信号
void MPU_IIC_Stop(void);	  			//发送IIC停止信号
void MPU_IIC_Send_Byte(u8 txd);			//IIC发送一个字节
u8 MPU_IIC_Read_Byte(unsigned char ack);//IIC读取一个字节
u8 MPU_IIC_Wait_Ack(void); 				//IIC等待ACK信号
void MPU_IIC_Ack(void);					//IIC发送ACK信号
void MPU_IIC_NAck(void);				//IIC不发送ACK信号

void IMPU_IC_Write_One_Byte(u8 daddr,u8 addr,u8 data);
u8 MPU_IIC_Read_One_Byte(u8 daddr,u8 addr);	  
#endif
















