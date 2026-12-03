#ifndef SPI_h
#define SPI_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

//SPI初始化
void SPI1_Init(void);
//SPI收发函数
void SPI_Send_Byte(uint8_t Byte);

//虚拟占位函数
void SPI_FLASH_Send_byte(uint8_t Byte);
uint8_t SPI_FLASH_Read_byte(void);


#endif