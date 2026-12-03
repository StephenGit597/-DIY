#ifndef I2C_h
#define I2C_h
//寄存器基本头文件
#include"STM32F103C8T6.h"
//DMA头文件
#include"DMA.h"

//单片机时间戳
extern volatile uint64_t currenttim;
//APB1时钟配置
extern uint8_t APB1_Clock;
//I2C状态标志位
extern uint8_t I2C1_Init_OK;
extern uint8_t I2C1_Error_Num;
extern uint8_t I2C1_Restart_Num;
extern uint8_t I2C1_Fault;
#define I2C1_Error_Max_Num 15
#define I2C1_Restart_Max_Num 3
/*I2C错误说明，错误分为CPU传输错误和DMA自动传输错误
CPU传输错误判定为超时 然而没有等待标志位；
DMA传输错误判定为传输超时；
出现一次错误 计数加一 错误计数 每100ms 清零一次
*/
//PCA9548_I2C工作状态
extern uint8_t TCA9548_channels;
//PCA9548_I2C地址
#define PCA9548_i2c_address 0x70

//I2C 通讯宏定义 
//I2C 主机模式选择
#define I2C_Mode_Standard 100
#define I2C_Mode_Fast 400
//I2C 总线最大等待时间
#define I2C1_Bus_Wait_Max_Time 3
#define I2C1_Start_Bit_Wait_Max_Time 2
#define I2C1_Addressing_Wait_Max_Time 2
#define I2C1_ACK_Max_Wait_Time 2
#define I2C1_Last_Transfer_Wait_Max_Time 2
#define I2C1_Transfer_Success 0
//I2C 通讯故障退出定义
#define I2C1_Bus_Wait_Timeout 1
#define I2C1_Start_Bit_Wait_Timeout 2
#define I2C1_Addressing_Wait_Timeout 3
#define I2C1_ACK_Max_Wait_Timeout 4
#define I2C1_Last_Transfer_Wait_Timeout 5
#define I2C1_Error_Max_Out 6

//I2C_Init
void I2C1_Master_Init(uint16_t I2C_Mode);
//I2C Send
uint8_t I2C1_Send(uint8_t addr,uint8_t len,uint8_t *data);
void I2C_DMA_Send(uint8_t addr,uint16_t len,uint8_t *data);

//PCA9548 I2C拓展坞的使用
void TCA9548_Open_Channel(uint8_t i2c_address,uint8_t channel);
void TCA9548_Close_Channel(uint8_t i2c_address,uint8_t channel);
void TCA9548_Close_All(uint8_t i2c_address);

#endif