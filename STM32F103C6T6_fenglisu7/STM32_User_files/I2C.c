#include"I2C.h"

//I2C工作状态
uint8_t I2C1_Init_OK=0;//I2C初始化完成
uint8_t I2C1_Error_Num=0;//I2C错误计数
uint8_t I2C1_Restart_Num=0;//I2C自动重启计数
uint8_t I2C1_Fault=0;//I2C 故障标志位
//PCA9548_I2C通道开启状态
uint8_t TCA9548_channels=0;

//I2C主机模式初始化
void I2C1_Master_Init(uint16_t I2C_Mode)
{
	//I2C已经初始化完成 或者I2C已经报故障就不进行再次初始化
	if((I2C1_Init_OK==1)||(I2C1_Fault==1))
	{
		return;
	}
	//读取APB1时钟频率确定输入频率
	I2C1->CR2=APB1_Clock;
	if(I2C_Mode==100)
	{
		//配置标准模式分频值
		I2C1->CCR=180;
		I2C1->CCR=(I2C1->CCR&0xFFFF7FFF)|I2Cx_Clock_Control_Register_Sm_Mode;
		//配置标准模式的最大上升时间
		I2C1->TRISE=37;
	}
	else if(I2C_Mode==400)
	{
		//设置快速模式下的分频值
		I2C1->CCR=(I2C1->CCR&0xFFFF7FFF)|I2Cx_Clock_Control_Register_Fm_Mode;
		I2C1->CCR=30;
		//配置快速模式的最大上升时间
		I2C1->TRISE=12;
	}
	else
	{
		//输入其它默认100HZ标准模式
		I2C1->CCR=180;
		I2C1->CCR=(I2C1->CCR&0xFFFF7FFF)|I2Cx_Clock_Control_Register_Sm_Mode;
		//配置标准模式的最大上升时间
		I2C1->TRISE=37;
	}
	//使能I2C
	I2C1->CR1=(I2C1->CR1&0xFFFFFFFE)|I2Cx_Control_Register_1_Peripheral_enable;
	//I2C1 初始化完成标志位置一
	I2C1_Init_OK=1;
}

//I2C 主机发送函数
uint8_t I2C1_Send(uint8_t addr,uint8_t len,uint8_t *data)
{
	//判定I2C错误是否超限 没有初始化 或者已经判定故障 不进入逻辑
	if((I2C1_Error_Num>=I2C1_Error_Max_Num)||(I2C1_Init_OK==0)||(I2C1_Fault==1))
	{
		return(I2C1_Error_Max_Out);
	}
	//I2C1当前的时间戳（用于判断等待超时）
	uint64_t I2C1_now=currenttim;
	//等待I2C 总线空闲
	while(I2C1->SR2&I2Cx_Status_Register_2_flag_Bus_busy)
	{
		if(currenttim-I2C1_now>=I2C1_Bus_Wait_Max_Time)
		{
			//标识等待总线超时
			I2C1_Error_Num++;
			return(I2C1_Bus_Wait_Timeout);
		}
	}
	//发出起始位
	I2C1->CR1=(I2C1->CR1&0xFFFFFEFF)|I2Cx_Control_Register_1_Start_generation;
	//重新记录当前时间戳
	I2C1_now=currenttim;
	//等待发出起始位
	while((I2C1->SR1&I2Cx_Status_Register_1_Flag_Start_bit)==0)
	{
		if(currenttim-I2C1_now>=I2C1_Start_Bit_Wait_Max_Time)
		{
			//起始位等待发出超时
			I2C1_Error_Num++;
			return(I2C1_Start_Bit_Wait_Timeout);
		}
	}
	//发送地址写方向
	I2C1->DR=(addr<<1)|0x00;
	//重新记录当前时间戳
	I2C1_now=currenttim;
	//等待I2C寻址阶段
	while((I2C1->SR1&0x00000002)==0)
	{
		if(currenttim-I2C1_now>I2C1_Addressing_Wait_Max_Time)
		{
			//寻址阶段超时
			I2C1_Error_Num++;
			return(I2C1_Addressing_Wait_Timeout);
		}
	}
	//读取SR1 SR2 清除ADDR标志位
	(void)I2C1->SR1;
	(void)I2C1->SR2;
	//开始传输数据
	for(uint8_t i=0;i<len;i++)
	{
		//重新记录当前时间戳
		I2C1_now=currenttim;
		//等待从机应答
		while((I2C1->SR1&0x00000080)==0)
		{
			//从机应答超时
			if(currenttim-I2C1_now>I2C1_ACK_Max_Wait_Time)
			{
				I2C1_Error_Num++;
				return(I2C1_ACK_Max_Wait_Timeout);
			}
		}
		//以此放入传输数据
		I2C1->DR=data[i];
	}
	//重新记录当前时间戳
	I2C1_now=currenttim;
	//等待最后字节传输完毕
	while((I2C1->SR1&0x00000004)==0)
	{
		if(currenttim-I2C1_now>I2C1_Last_Transfer_Wait_Max_Time)
		{
			I2C1_Error_Num++;
			return(I2C1_Last_Transfer_Wait_Timeout);
		}
	}
	//发送停止信号
	I2C1->CR1=(I2C1->CR1&0xFFFFFDFF)|I2Cx_Control_Register_1_Stop_generation;
	//完整走完流程
	return(I2C1_Transfer_Success);
}

//I2C DMA Send
void I2C_DMA_Send(uint8_t addr,uint16_t len,uint8_t *data)
{
	//判定I2C错误是否超限 没有初始化 或者已经判定故障 不进入逻辑
	if((I2C1_Error_Num>=I2C1_Error_Max_Num)||(I2C1_Init_OK==0)||(I2C1_Fault==1))
	{
		return;
	}
	//I2C1当前的时间戳（用于判断等待超时）
	uint64_t I2C1_now=currenttim;
	//等待I2C 总线空闲
	while(I2C1->SR2&I2Cx_Status_Register_2_flag_Bus_busy)
	{
		if(currenttim-I2C1_now>=I2C1_Bus_Wait_Max_Time)
		{
			//标识等待总线超时
			I2C1_Error_Num++;
			return;
		}
	}
	//发出起始位
	I2C1->CR1=(I2C1->CR1&0xFFFFFEFF)|I2Cx_Control_Register_1_Start_generation;
	//重新记录当前时间戳
	I2C1_now=currenttim;
	//等待发出起始位
	while((I2C1->SR1&I2Cx_Status_Register_1_Flag_Start_bit)==0)
	{
		if(currenttim-I2C1_now>=I2C1_Start_Bit_Wait_Max_Time)
		{
			//起始位等待发出超时
			I2C1_Error_Num++;
			return;
		}
	}
	//发送地址写方向
	I2C1->DR=(addr<<1)|0x00;
	//重新记录当前时间戳
	I2C1_now=currenttim;
	//等待I2C寻址阶段
	while((I2C1->SR1&0x00000002)==0)
	{
		if(currenttim-I2C1_now>I2C1_Addressing_Wait_Max_Time)
		{
			//寻址阶段超时
			I2C1_Error_Num++;
			return;
		}
	}
	//读取SR1 SR2 清除ADDR标志位
	(void)I2C1->SR1;
	(void)I2C1->SR2;
	//发送屏幕操作的起始地址像素
	I2C1->DR=0x40;
	I2C1_now=currenttim;
	while((I2C1->SR1&0x00000080)==0)//等待数据数据头发送完成
	{
		if(currenttim-I2C1_now>I2C1_ACK_Max_Wait_Time)
		{
			//从机应答超时
			I2C1_Error_Num++;
			return;
		}
	}
	DMA1_Channel6->CMAR=(uint32_t)data;//配置存储器地址
	DMA1_Channel6->CPAR=(uint32_t)&I2C1->DR;//配置I2C数据发送寄存器地址
	DMA1_Channel6->CNDTR=len;//配置传输长度
	I2C_DMA_Tx=1;//配置开始硬件DMA
	I2C1->CR2=(I2C1->CR2&0xFFFFF7FF)|(0x1<<11);//使能I2C1 DMA Request
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFFE)|0x1;//使能DMA
	return;
}

//TCA9548_I2C拓展器开启设置函数
void TCA9548_Open_Channel(uint8_t i2c_address,uint8_t channel)
{
    uint8_t buf = 0x00;    
    buf = 1 << channel;
    TCA9548_channels |= buf;
	uint8_t temp[1]={TCA9548_channels};
	I2C1_Send(i2c_address<<0x01,1,temp);
}

void TCA9548_Close_Channel(uint8_t i2c_address,uint8_t channel)
{
    uint8_t buf = 0x00;    
    buf = 1 << channel;    
    TCA9548_channels ^= buf;
    uint8_t temp[1]={TCA9548_channels};
	I2C1_Send(i2c_address<<0x01,1,temp);
}

void TCA9548_Close_All(uint8_t i2c_address)
{
    TCA9548_channels = 0x00;
    uint8_t temp[1]={TCA9548_channels};
	I2C1_Send(i2c_address<<0x01,1,temp);
}