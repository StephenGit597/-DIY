#ifndef NVIC_h
#define NVIC_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

void Set_Generall_interrput_priority(void);
void Set_DMA_Channel3_interrput_priority(void);
void Set_DMA_Channel6_Interrupt_priority(void);

#endif