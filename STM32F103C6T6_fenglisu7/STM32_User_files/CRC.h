#ifndef CRC_h
#define CRC_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

//获取CRC校验值函数
uint32_t Get_CRC(uint8_t *Array,uint8_t len);

#endif