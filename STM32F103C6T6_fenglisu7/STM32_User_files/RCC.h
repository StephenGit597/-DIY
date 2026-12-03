#ifndef RCC_h
#define RCC_h
//寄存器基本头文件
#include"STM32F103C8T6.h"
//数学计算头文件
#include"math.h"
//系统时钟配置
//PLLMUL
#define PLL_MUL_Min 2
#define PLL_MUL_Max 16
//AHB分频
#define AHB_PRE_1 1
#define AHB_PRE_2 2
#define AHB_PRE_4 4
#define AHB_PRE_8 8
#define AHB_PRE_16 16
#define AHB_PRE_64 64
#define AHB_PRE_128 128
#define AHB_PRE_256 256
#define AHB_PRE_512 512
#define AHB_PER_Max 512
//APB1分频
#define APB1_PRE_1 1
#define APB1_PRE_2 2
#define APB1_PRE_4 4
#define APB1_PRE_8 8
#define APB1_PRE_16 16
#define APB1_PRE_Max 16
//APB2分频
#define APB2_PRE_1 1
#define APB2_PRE_2 2
#define APB2_PRE_4 4
#define APB2_PRE_8 8
#define APB2_PRE_16 16
#define APB2_PRE_Max 16
//ADC分频
#define ADC_PRE_2 2
#define ADC_PRE_4 4
#define ADC_PRE_6 6
#define ADC_PRE_8 8
#define ADC_PRE_Max 8

//整体时钟系统初始化函数
void System_Clock_Init(uint8_t PLLMUL,uint16_t AHB_PRE,uint8_t APB1_PRE,uint8_t APB2_PRE,uint8_t ADC_PRE);
//外频时钟
#define HSE_Clock_Feq 8
//实际初始化 时钟配置
extern uint8_t AHB_Clock;
extern uint8_t APB1_Clock;
extern uint8_t APB2_Clock;

//外设时钟初始化
//AHB外设时钟初始化
void DMA_Clock_Init(void);
void CRC_Clock_Init(void);
//GPIO时钟初始化
void GPIOA_Clock_Init(void);
void GPIOB_Clock_Init(void);
void AFIO_CLock_Init(void);
//定时器时钟初始化
void TIM3_Clock_Init(void);
//通讯接口
//I2C时钟初始化
void I2C_Clock_Init(void);
//串口1时钟初始化
void UART1_Clock_Init(void);
//串口2时钟初始化
void UART2_Clock_Init(void);

#endif