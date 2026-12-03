#ifndef Systick_h
#define Systick_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

extern volatile uint64_t currenttim;
void Systick_Init_For_1ms_Interrupt(void);
void MS_Delay(uint8_t ms);
void US_Delay(uint8_t us);

#endif