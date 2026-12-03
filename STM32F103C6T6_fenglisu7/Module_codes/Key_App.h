#ifndef Key_App_h
#define Key_App_h

//串口APP头文件
#include"USART_APP.h"
//OLED头文件
#include"OLED.h"
//TIM1637头文件
#include"TIM1637.h"

//按键状态变量声明
extern uint64_t key_now;//按键获取时间戳
extern uint8_t key_1;//按键第一次读取到的值
extern uint8_t key_2;//按键第二次读取到的值
extern uint8_t Key_3;//按键稳定后检测值（放下或者变化）
extern uint8_t key_first_ok;//按键第一次扫描完成标志位
extern uint8_t key_flag;//按键按下并且已稳定标志位
extern uint8_t long_wait_flag;//Key2长按等待标志位
extern uint8_t long_wait_flag_now;//Key2长按时间戳
extern uint8_t key_temp;//按键缓冲区
extern uint8_t key_value;//最终扫描得到的按键值
//长按判断等待时间
#define Key_Long_Press_Time 1500


#define Key_None_define 7

//检测按键函数
uint8_t Key_Scan(void);
//按键功能函数
void key_App_Function(void);

#endif