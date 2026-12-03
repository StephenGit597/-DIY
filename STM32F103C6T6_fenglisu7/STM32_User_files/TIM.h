#ifndef TIM_h
#define TIM_h
//寄存器基本头文件
#include"STM32F103C8T6.h"
//时钟配置头文件
#include"RCC.h"

extern uint64_t LED1_Now;//LED1 闪烁更新时间戳
extern uint64_t LED2_Now;//LED2 闪烁更新时间戳
extern uint64_t LED3_Now;//LED3 闪烁更新时间戳
extern uint64_t LED4_Now;//LED4 闪烁更新时间戳
extern float LED1_Sin_Function_value; //单位s
extern float LED2_Sin_Function_value; //单位s
extern float LED3_Sin_Function_value; //单位s
extern float LED4_Sin_Function_value; //单位s

//数学三角函数定义
#define Pi 3.141f
#define W 0.318f
#define Float_Error 0.001f
#define LED_Feq_PSC 10
#define LED_Target_Period_Num 100
#define LED_Refresh_Gap 5

//输入 目标频率：Feq_PSC 单位10Khz 目标 周期：Target_Period_Num 单位:个
void TIM3_Init_For_Led(uint16_t Feq_PSC,uint16_t Target_Period_Num);

//获取LED变化值函数
uint16_t Get_Led_CCR(float Sin_Function_value);

#endif