#include"UART.h"

//串口1初始化完成标志位
uint8_t UART1_Init_ok=0;
//串口1 主机串口或从机串口故障标志位
uint8_t UART1_Fault=0;
//串口1错误计数
uint8_t UART1_Error_Num=0;
//串口1重启计数
uint8_t UART1_Restart_Num=0;
//串口1缓冲区
volatile uint8_t URAT1_Receive_Buffer[UART_Receive_Buffer_Size];
//串口1硬件写指针(下一次硬件要写到的位置)
volatile uint8_t UART1_UART_Receive_Buffer_Write=0;
//串口1处理指针(下一次软件处理要到的位置)
volatile uint8_t UART1_UART_Receive_Buffer_Read=0;
//串口1接收缓存已满标志位
volatile uint8_t UART1_Receive_Buffer_Is_Full=0;

//串口2初始化完成标志位
uint8_t UART2_Init_ok=0;
//串口2 主机串口或从机串口故障标志位
uint8_t UART2_Fault=0;
//串口2错误计数
uint8_t UART2_Error_Num=0;
//串口2重启计数
uint8_t UART2_Restart_Num=0;
//串口2缓冲区
volatile uint8_t URAT2_Receive_Buffer[UART_Receive_Buffer_Size];
//串口2硬件写指针(下一次硬件要写到的位置)
volatile uint8_t UART2_UART_Receive_Buffer_Write=0;
//串口2处理指针(下一次软件处理要到的位置)
volatile uint8_t UART2_UART_Receive_Buffer_Read=0;
//串口2接收缓存已满标志位
volatile uint8_t UART2_Receive_Buffer_Is_Full=0;

//先确保UART2时钟开启
void UART2_Init(void)
{
	//串口2主机或者从机故障或者已经完成初始化直接退出
	if((UART2_Fault==1)||(UART2_Init_ok==1))
	{
		return;
	}
	//设置波特率9600
	USART1->BRR=0x1D4C;
	//设置8位数据格式 1位停止位 无校验
	USART2->CR1=(USART2->CR1&0xFFFFEFFF)|USARTx_Control_Register_1_Word_Length_8b;
	USART2->CR2=(USART2->CR2&0xFFFFCFFF)|USARTx_Control_Register_2_STOP_bits_1;
	//使能中断
	USART2->CR1=(USART2->CR1&0xFFFFFFDF)|USARTx_Control_Register_1_RXNE_Interrupt_Enable;//使能串口接收中断
	//使能串口发送接收
	USART2->CR1=(USART2->CR1&0xFFFFFFFB)|USARTx_Control_Register_1_Receiver_Enable;
	USART2->CR1=(USART2->CR1&0xFFFFFFF7)|USARTx_Control_Register_1_Transmitter_Enable;
	//使能外设
	USART2->CR1=(USART2->CR1&0xFFFFDFFF)|USARTx_Control_Register_1_Enable_USART;
	//串口2初始化完成标志位置一
	UART2_Init_ok=1;
}

//UART1 字节发送函数
void UART1_Send_Byte(uint8_t Byte)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART1_Init_ok==0)||(UART1_Fault==1)||(UART1_Error_Num>=USART1_Error_Max_Num))
	{
		return;
	}
	//获取当前串口发送时间戳
	uint64_t USART1_Now=currenttim;
	while((USART1->SR&USARTx_Status_Register_Transmit_Data_Register_Empty)==0)
	{
		if(currenttim-USART1_Now>UART1_TXE_Wait_Max_Time)
		{
			//超时退出
			UART1_Error_Num++;
			return;
		}
	}
	//放入发送数据
	USART1->DR=Byte;
}

//UART1 数组发送函数
void UART1_Send_Array(uint8_t *Byte,uint8_t len)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART1_Init_ok==0)||(UART1_Fault==1)||(UART1_Error_Num>=USART1_Error_Max_Num))
	{
		return;
	}
	for(uint8_t i=0;i<len;i++)
	{
		UART1_Send_Byte(*Byte);
		Byte++;
	}
}

//UART2 字节发送函数
void UART2_Send_Byte(uint8_t Byte)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART2_Init_ok==0)||(UART2_Fault==1)||(UART2_Error_Num>=USART2_Error_Max_Num))
	{
		return;
	}
	//获取当前串口发送时间戳
	uint64_t USART2_Now=currenttim;
	while((USART2->SR&USARTx_Status_Register_Transmit_Data_Register_Empty)==0)
	{
		if(currenttim-USART2_Now>UART2_TXE_Wait_Max_Time)
		{
			//超时退出
			UART2_Error_Num++;
			return;
		}
	}
	//放入发送数据
	USART2->DR=Byte;
}

//UART2 数组发送函数
void UART2_Send_Array(uint8_t *Byte,uint8_t len)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART2_Init_ok==0)||(UART2_Fault==1)||(UART2_Error_Num>=USART2_Error_Max_Num))
	{
		return;
	}
	for(uint8_t i=0;i<len;i++)
	{
		UART2_Send_Byte(*Byte);
		Byte++;
	}
}

//UART2中断服务函数
void USART2_IRQHandler(void)
{
	//串口1接收数据
	if(USART2->SR&USARTx_Status_Register_Read_Data_Register_Not_Empty)
	{
		//清除标志位
		USART2->SR=~USARTx_Status_Register_Read_Data_Register_Not_Empty;
		//判断缓冲区是否已满 如果已满 将不在接收数据
		if(!((UART2_UART_Receive_Buffer_Write+1)%UART_Receive_Buffer_Size==UART2_UART_Receive_Buffer_Read))//还有空间
		{
			//清除串口缓冲区已满标志位
			UART2_Receive_Buffer_Is_Full=0;
			//存放数据
			URAT2_Receive_Buffer[UART2_UART_Receive_Buffer_Write]=USART1->DR;
			//增加指针
			UART2_UART_Receive_Buffer_Write=(UART2_UART_Receive_Buffer_Write+1)%UART_Receive_Buffer_Size;
		}
		else//串口缓冲已满
		{
			UART2_Receive_Buffer_Is_Full=1;
		}
	}
}

//先确保UART1时钟开启
void UART1_Init(void)
{
	//设置波特率115200
	USART1->BRR=0x0271;
	//设置8位数据格式 1位停止位 使能奇校验
	USART1->CR1=(USART1->CR1&0xFFFFEFFF)|USARTx_Control_Register_1_Word_Length_8b;
	USART1->CR1=(USART1->CR1&0xFFFFFBFF)|USARTx_Control_Register_1_Parity_Control_Enable;
	USART1->CR1=(USART1->CR1&0xFFFFFDFF)|USARTx_Control_Register_1_Parity_Selection_Even;
	USART1->CR2=(USART1->CR2&0xFFFFCFFF)|USARTx_Control_Register_2_STOP_bits_1;
	//使能中断
	USART1->CR1=(USART1->CR1&0xFFFFFFDF)|USARTx_Control_Register_1_RXNE_Interrupt_Enable;//使能串口接收中断
	USART1->CR1=(USART1->CR1&0xFFFFFEFF)|USARTx_Control_Register_1_Parity_Error_IE;//使能串口校验错误中断
	//使能串口发送接收
	USART1->CR1=(USART1->CR1&0xFFFFFFFB)|USARTx_Control_Register_1_Receiver_Enable;
	USART1->CR1=(USART1->CR1&0xFFFFFFF7)|USARTx_Control_Register_1_Transmitter_Enable;
	//使能串口1硬件流控
	USART1->CR3=(USART1->CR3&0xFFFFFEFF)|USARTx_Control_Register_3_RTS_enable;//RTS
	USART1->CR3=(USART1->CR3&0xFFFFFDFF)|USARTx_Control_Register_3_CTS_enable;//CTS
	//使能外设
	USART1->CR1=(USART1->CR1&0xFFFFDFFF)|USARTx_Control_Register_1_Enable_USART;
	//串口1初始化完成标志位置一
	UART1_Init_ok=1;
}

void USART1_IRQHandler(void)
{
	//串口奇偶校验错误
	if(USART1->SR&USARTx_Status_Register_Parity_Error)
	{
		//清除标志位
		USART1->SR=~USARTx_Status_Register_Parity_Error;
		//串口1奇偶校验失败 串口1错误加一
		UART1_Error_Num=UART1_Error_Num+1;
	}
	//串口1接收数据
	if(USART1->SR&USARTx_Status_Register_Read_Data_Register_Not_Empty)
	{
		//清除标志位
		USART1->SR=~USARTx_Status_Register_Read_Data_Register_Not_Empty;
		//判断缓冲区是否已满 如果已满 将不在接收数据
		if(!((UART1_UART_Receive_Buffer_Write+1)%UART_Receive_Buffer_Size==UART1_UART_Receive_Buffer_Read))//还有空间
		{
			//清除串口缓冲区已满标志位
			UART1_Receive_Buffer_Is_Full=0;
			//存放数据
			URAT1_Receive_Buffer[UART1_UART_Receive_Buffer_Write]=USART1->DR;
			//增加指针
			UART1_UART_Receive_Buffer_Write=(UART1_UART_Receive_Buffer_Write+1)%UART_Receive_Buffer_Size;
		}
		else//串口缓冲已满
		{
			UART1_Receive_Buffer_Is_Full=1;
		}
		
	}
}

