#ifndef TIM1637_h
#define TIM1637_h

//延时函数与单片机时间戳头文件
#include"Systick.h"
//GPIO硬件操作头文件
#include"STM32F103C8_GPIO.h"

//I2C模拟延时
#define I2C_GPIO_Delay_Time_us 10
//模拟I2C错误计数
extern uint8_t I2C_GPIO_Error_Num;
#define I2C_GPIO_Error_Max_Num 5
//模拟I2C重启计数
extern uint8_t I2C_GPIO_Restart_Num;
#define I2C_GPIO_Restart_Max_Num 3
//模拟I2C故障标志位
extern uint8_t I2C_GPIO_Fault;
//TIM1637可以写入标志位
extern uint8_t TIM1637_Write_Ok;
//数码管更新时间戳
extern uint64_t TIM1637_Now;
#define TIM1637_Refresh_Gap 100
//数码管显示缓存数组
extern uint8_t TIM1637_Display_Buffer[4];
//数码管段码表
//0 1 2 3 4 5 6 7 8 9 A b C d E F Null
extern const uint8_t Segcode[17];
/*显示地址约定*/
//第一个：0xC0 第二个：0xC1 第三个：0xC2 第四个：0xC3

//TIM1637功能宏
//开关
#define TIM1637_Display_Off 0x80
#define TIM1637_Display_On 0x88
//设置亮度
#define TIM1637_Set_Brightness_normal 0x87

//地址模式
#define TIM1637_Address_Mode_Fixed 0x44

//起始地址
#define TIM1637_Start_Address 0xC0

/*--------------模拟协议底层IO操作函数---------------*/
void TM1637_W_GPIOA_Pin_11_SCL(uint8_t bit);
void TM1637_W_GPIOA_Pin_12_SDA(uint8_t bit);
uint8_t TM1637_R_GPIOA_Pin_12_SDA(void);
/*--------------模拟协议时序操作函数-----------------*/
void TM1637_Start(void);
void TIM1637_Stop(void);
uint8_t TIM1637_Receive_Ack(void);
void TIM1637_Write_Byte(uint8_t data);
/*--------------TIM1637写指令写数据函数---------------------*/
void TIM1637_Write_Cmd(uint8_t cmd);
void TIM1637_Write_Data(uint8_t addr,uint8_t data);
/*--------------TIM1637应用函数-----------------*/
void TIM1637_on_off_cmd(uint8_t on);
void TIM1637_SetBrightness(uint8_t bright);
void TIM1637_Init(void);
//更新显示内容
void TIM1637_Refresh(void);
//检查模拟I2C的错误是否超过阈值，如果超过模拟I2C1将自动重启三次，如果再次错误超过阈值将亮起故障灯提示用户手动处理
void Check_GPIO_Analog_I2C_Funtion(void);

#endif