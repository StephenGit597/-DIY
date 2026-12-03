#ifndef GPIO_h
#define GPIO_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

//按键读取引脚初始化
void GPIOB_Pin_12_13_14_15_Init_For_Key(void);

//指示灯模块引脚初始化
void GPIOA_Pin_6_7_GPIOB_Pin_0_1_Init_For_Tim3(void);

//数码管模拟I2C引脚初始化
void GPIOB_Pin_8_9_Init_For_TIM1637(void);

//I2C1引脚初始化
void GPIOB_Pin_6_7_Init_For_I2C1(void);

//串口1引脚初始化
void GPIOA_Pin_9_10_Init_For_UART1(void);

//串口2引脚初始化
void GPIOA_Pin_2_3_Init_For_UART2(void);

//AFIO TIM2引脚重映射
void TIM2_Pin_Partial_Remap(void);

//TIM2 CH3 CH4 重映射后的引脚初始化
void GPIOB_Pin_10_11_Init_For_Tim2(void);


#endif