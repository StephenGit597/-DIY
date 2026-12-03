#ifndef DMA_h
#define DMA_h
//寄存器基本头文件
#include"STM32F103C8T6.h"
#include"OLED.h"

extern volatile uint8_t SPI_DMA_Tx_OK;
extern volatile uint8_t I2C_DMA_Tx;

void DMA1_Channel3_Init_for_SPI1(void);
void DMA1_Channel6_Init_For_I2C1(void);

#endif