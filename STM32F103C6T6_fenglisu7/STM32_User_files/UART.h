#ifndef UART_h
#define UART_h
//寄存器基本头文件
#include"STM32F103C8T6.h"

//单片机时间戳
extern volatile uint64_t currenttim;

//串口缓冲区最大
#define UART_Receive_Buffer_Size 84 
//APP函数串口处理数组长度
#define UART_process_arrry_Size 60

//串口1初始化完成标志位
extern uint8_t UART1_Init_ok;
//串口1 主机串口或从机串口故障标志位
extern uint8_t UART1_Fault;
#define UART1_TXE_Wait_Max_Time 5
//串口1错误计数
extern uint8_t UART1_Error_Num;
#define USART1_Error_Max_Num 5
//串口1重启计数
extern uint8_t UART1_Restart_Num;
#define UART1_Restart_Max_Num 3
//串口1缓冲区
extern volatile uint8_t URAT1_Receive_Buffer[UART_Receive_Buffer_Size];
//串口1硬件写指针(下一次硬件要写到的位置)
extern volatile uint8_t UART1_UART_Receive_Buffer_Write;
//串口1处理指针(下一次软件处理要到的位置)
extern volatile uint8_t UART1_UART_Receive_Buffer_Read;
//串口1接收缓存已满标志位
extern volatile uint8_t UART1_Receive_Buffer_Is_Full;

//串口2初始化完成标志位
extern uint8_t UART2_Init_ok;
//串口2 主机串口或从机串口故障标志位
extern uint8_t UART2_Fault;
#define UART2_TXE_Wait_Max_Time 5
//串口2错误计数
extern uint8_t UART2_Error_Num;
#define USART2_Error_Max_Num 5
//串口2重启计数
extern uint8_t UART2_Restart_Num;
#define UART2_Restart_Max_Num 3
//串口2缓冲区
extern volatile uint8_t URAT2_Receive_Buffer[UART_Receive_Buffer_Size];
//串口2硬件写指针(下一次硬件要写到的位置)
extern volatile uint8_t UART2_UART_Receive_Buffer_Write;
//串口2处理指针(下一次软件处理要到的位置)
extern volatile uint8_t UART2_UART_Receive_Buffer_Read;
//串口1接收缓存已满标志位
extern volatile uint8_t UART2_Receive_Buffer_Is_Full;

//串口初始化函数
void UART1_Init(void);
void UART2_Init(void);

//UART1 字节发送函数
void UART1_Send_Byte(uint8_t Byte);
//UART1 数组发送函数
void UART1_Send_Array(uint8_t *Byte,uint8_t len);
//UART2 字节发送函数
void UART2_Send_Byte(uint8_t Byte);
//UART2 数组发送函数
void UART2_Send_Array(uint8_t *Byte,uint8_t len);

#endif