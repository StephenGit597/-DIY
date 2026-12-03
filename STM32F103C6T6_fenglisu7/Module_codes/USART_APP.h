#ifndef USART_APP_h
#define USART_APP_h

//延时函数与时间戳头文件
#include"Systick.h"
//I2C时钟使能头文件
#include"RCC.h"
//UART操作头文件
#include"UART.h"
//CRC操作头文件
#include"CRC.h"

//UART1
//串口1和主机握手状态
extern uint8_t UART1_Slaver_handshake_status;
//握手命令（从机发给主机 主机原样发给从机）
extern uint8_t UART1_handshake_Cmd[3];
#define UART1_handshake_Cmd_Length 3
#define UART1_Slaver_handshake_status_No 0
#define UART1_Slaver_handshake_status_Yes 1
//握手后自己和另外一方呼叫的指令
extern uint8_t UART1_Send_I_am_Fine[3];
#define UART1_Send_I_am_Fine_Cmd_Length 3
//握手后 串口软件看门狗计时时间戳
extern uint64_t UART1_Wait_I_am_Fine_Now;
//等待对方我还好最大时间
#define UART1_Wait_I_am_Fine_Max_Time 1000
//握手后 从机发送我还好时间戳
extern uint64_t UART1_Send_I_am_Fine_Now;
//从机发送我还好间隔
#define UART1_Send_I_am_Fine_Gap 500
//串口一个指令还没有发完
extern uint8_t UART1_cmd_wait_flag;
//指令接收完全状态
#define UART1_Cmd_Receive_No 0
#define UART1_Cmd_Receive_Yes 1
//指令接收等待时间戳
extern uint64_t UART1_cmd_wait_now;
#define UART1_wait_max_time 70
//指令帧头
#define UART1_cmd0_head 0xA5
#define UART1_cmd1_head 0xA0
#define UART1_cmd2_head 0xA1
#define UART1_cmd3_head 0xA2
//指令帧尾
#define UART1_cmd_tail 0xAA
//指令长度
#define URAT1_cmd0_length 3
#define URAT1_cmd1_length 8
#define URAT1_cmd2_length 9
#define URAT1_cmd3_length 11
//已识别到的串口帧头标志位
extern uint8_t UART1_Cmd_Flag;
//指令处理标志位
#define UART1_cmd0_Flag 4
#define UART1_cmd1_Flag 1
#define UART1_cmd2_Flag 2
#define UART1_cmd3_Flag 3
//各指令需要CRC校验的字节数
#define URAT1_cmd1_CRC_length 3
#define URAT1_cmd2_CRC_length 4
#define URAT1_cmd3_CRC_length 5
//CRC校验结果所占字节数
#define CRC_Length 4


//UART2
//串口一个指令还没有发完
extern uint8_t UART2_cmd_wait_flag;
//指令接收完全状态
#define UART2_Cmd_Receive_No 0
#define UART2_Cmd_Receive_Yes 1
//指令接收等待时间戳
extern uint64_t UART2_cmd_wait_now;
#define UART2_wait_max_time 70
//指令帧头
//第一个字节
#define UART2_Cmd_Head1 '$'
//第二个字节
#define UART2_Cmd_Head2_Data 'D'
#define UART2_Cmd_Head2_Analog 'A'
//指令帧尾
#define UART2_cmd_tail '#'
//指令长度
#define URAT2_cmd_Data_length 43
#define URAT2_cmd_Analog_length 60
//已识别到的串口帧头标志位
extern uint8_t UART2_Cmd_Flag;
//指令处理标志位
#define UART2_cmd_Data_Flag 1
#define UART2_cmd_Analog_Flag 2

//巡线模块数据
//x1,x2,x3,x4,x5,x6,x7,x8
extern uint8_t Line_Waiking_data;
//巡线模块获取数据请求已发送标志位
extern uint8_t Line_Waiking_Ask;
//巡线触发时间戳
extern uint64_t Line_Waiking_data_Trigger_Now;
#define Line_Waiking_data_Trigger_Gap 35
//巡线模块正在校准标志位
extern uint8_t Line_Waiking_Dector_calibration;
//巡线模块第一次上电标志位
extern uint8_t Line_Waiking_Dector_First_On;
//巡线模块上电时间戳
extern uint64_t Line_Waiking_Dector_On_Now;
#define Line_Waiking_Dector_On_Wait_Time 5000

//串口函数:
//从机发送握手指令
void Slaver_Send_Handshake(void);
//从机定时回应主机
void Slaver_send_I_Am_Fine_To_Master(void);
//检验串口1回应超时
void Check_Master_I_Am_Fine_Is_Timeout(void);
//UART1接收函数
void USART1_App(void);
//和巡线模块通信
void USART2_APP(void);
//发送八路巡线模块命令
void USART2_Send_Control_Data(uint8_t adjust_on,uint8_t digital_on,uint8_t analog_on);
//获取八路巡线模块数据
void Ask_Eight_Line_Dector_Function(void);
//检查UART1是否错误超限
void Check_UART1_Function(void);
//检查UART2是的错误超限
void Check_UART2_Function(void);

#endif

/*串口协议
串口1
上电后 从机主动向主机发送获取数据请求（握手） 发送
主机回应成功后
主机接收从机上报的数据 从机接收主机下放的数据 主机在一定时间会发送特殊指令表示自己还活着 从机在一定时间会发送特殊指令表示自己还活着
从机通过对主机发来的数据奇偶校验 CRC 校验错误数 判断串口线或者主机是否故障 然后接收主机发的我还活着指令
如果错误超限 从机不在处理串口数据 开始亮警示灯 提示用户处理故障后 手动按下重新初始化自己串口按钮 再次向主机发送获取数据请求
主机通过对从机发来的数据奇偶校验 CRC 校验错误数 判断串口线或者从机是否故障 然后接收从发的我还活着指令
如果错误超限 主机不在处理串口数据 开始亮警示灯 提示用户处理故障后 手动按下重新初始化自己串口按钮 等待从机发送获取数据请求
由于是从机向主机握手 在故障重新初始化的适合 应该是先重启主机串口 再重启从机串口

变量数据传输指令
约定大于一字节的数据（校验位）传输高位在前
cmd0 指令头0xA5
0xA5 0x27握手指令
0xA5 0x21回应指令
cmd1 指令头0xA0 （8位变量编号） 变量 校验位 校验位 校验位 校验位 指令尾0xAF
cmd2 指令头0xA1 （16位变量编号） 变量 变量 校验位 校验位 校验位 校验位 指令尾0xAF
cmd3 指令头0xA2 （32位变量编号） 变量 变量 变量 变量 校验位 校验位 校验位 校验位 指令尾0xAF

串口2
传输指令
主机对从机的操控指令

*/