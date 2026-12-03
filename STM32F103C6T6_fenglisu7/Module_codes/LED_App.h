#ifndef LED_App_h
#define LED_App_h

//LED定时器头文件包含
#include"TIM.h"
//时间戳头文件包含
#include"Systick.h"
//I2C1故障标志位头文件包含
#include"I2C.h"
//UART1故障标志位头文件包含
#include"UART.h"
//数码管故障标志位头文件包含
#include"TIM1637.h"

//函数声明
//LED1 PA6 TIM3 CH1
void LED1_App_Funtion(void);
//LED2 PA7 TIM3 CH2
void LED2_App_Funtion(void);
//LED3 PB0 TIM3 CH3
void LED3_App_Funtion(void);
//LED4 PB1 TIM3 CH4
void LED4_App_Funtion(void);

#endif