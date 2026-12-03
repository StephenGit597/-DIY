#include"TIM1637.h"

//模拟I2C错误计数
uint8_t I2C_GPIO_Error_Num=0;
//模拟I2C重启计数
uint8_t I2C_GPIO_Restart_Num=0;
//模拟I2C故障标志位
uint8_t I2C_GPIO_Fault=0;
//TIM1637可以写入标志位
uint8_t TIM1637_Write_Ok=0;
//数码管更新时间戳
uint64_t TIM1637_Now=0;
//数码管显示缓存数组
uint8_t TIM1637_Display_Buffer[4]={};
//数码管段码表
//0 1 2 3 4 5 6 7 8 9 A b C d E F Null
const uint8_t Segcode[17]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71,0x00};

//模拟SCL写入
void TM1637_W_GPIOA_Pin_11_SCL(uint8_t bit)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	if(bit==0)
	{
		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFF7FF);
	}
	else if(bit==1)
	{
		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFF7FF)|(0x1<<11);
	}
	else
	{
		return;
	}
	//模拟延时10us(72Mhz)
	US_Delay(I2C_GPIO_Delay_Time_us);
}

//模拟SDA写入
void TM1637_W_GPIOA_Pin_12_SDA(uint8_t bit)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	if(bit==0)
	{
		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFEFFF);
	}
	else if(bit==1)
	{
		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFEFFF)|(0x1<<12);
	}
	else
	{
		return;
	}
	//模拟延时10us(72Mhz)
	US_Delay(I2C_GPIO_Delay_Time_us);
}

//模拟SDA读取
uint8_t TM1637_R_GPIOA_Pin_12_SDA(void)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return(0);
	}
	uint8_t result;
	if(GPIOA->GPIOx_IDR&0x00010000)
	{
		result=0;
	}
	else
	{
		result=1;
	}
	US_Delay(I2C_GPIO_Delay_Time_us);
	return(result);
}

//模拟I2C发起始信号
void TM1637_Start(void)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	TM1637_W_GPIOA_Pin_12_SDA(1);
	TM1637_W_GPIOA_Pin_11_SCL(1);
	TM1637_W_GPIOA_Pin_12_SDA(0);
	TM1637_W_GPIOA_Pin_11_SCL(0);
}

//模拟I2C发停止信号
void TIM1637_Stop(void)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	TM1637_W_GPIOA_Pin_11_SCL(0);
	TM1637_W_GPIOA_Pin_12_SDA(0);
	TM1637_W_GPIOA_Pin_11_SCL(1);
	TM1637_W_GPIOA_Pin_12_SDA(1);
}

//模拟I2C接收应答信号
uint8_t TIM1637_Receive_Ack(void)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return(0);
	}
	uint8_t ackbit=0;
	TM1637_W_GPIOA_Pin_12_SDA(1);
	TM1637_W_GPIOA_Pin_11_SCL(1);
	ackbit=TM1637_R_GPIOA_Pin_12_SDA();
	TM1637_W_GPIOA_Pin_11_SCL(0);
	return(ackbit);
}

//模拟I2C发送字节
void TIM1637_Write_Byte(uint8_t data)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	uint8_t i=0;
	//设置时钟低电平
	TM1637_W_GPIOA_Pin_11_SCL(0);
	for(i=0;i<8;i++)
	{
		if(data&0x01)
		{
			TM1637_W_GPIOA_Pin_12_SDA(1);
		}
		else
		{
			TM1637_W_GPIOA_Pin_12_SDA(0);
		}
		data=data>>1;
		TM1637_W_GPIOA_Pin_11_SCL(1);
		TM1637_W_GPIOA_Pin_11_SCL(0);
	}
}

//指定地址发送命令
void TIM1637_Write_Cmd(uint8_t cmd)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	uint8_t ack=0;
	TM1637_Start();
	TIM1637_Write_Byte(cmd);
	//检查是否有应答
	ack=TIM1637_Receive_Ack();
	if(ack==1)
	{
		//I2C错误计数加一
		I2C_GPIO_Error_Num=I2C_GPIO_Error_Num+1;
	}
	TIM1637_Stop();
}

//指定地址发送数据
void TIM1637_Write_Data(uint8_t addr,uint8_t data)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	uint8_t ack=0;
	TM1637_Start();
	TIM1637_Write_Byte(addr);
	ack=TIM1637_Receive_Ack();
	if(ack==1)
	{
		//I2C错误计数加一
		I2C_GPIO_Error_Num=I2C_GPIO_Error_Num+1;
	}
	TIM1637_Write_Byte(data);
	ack=TIM1637_Receive_Ack();
	if(ack==1)
	{
		//I2C错误计数加一
		I2C_GPIO_Error_Num=I2C_GPIO_Error_Num+1;
	}
	TIM1637_Stop();
}

//显示开关指令函数
void TIM1637_on_off_cmd(uint8_t on)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	if(on==0)
	{
		//0x80关显示
		TIM1637_Write_Cmd(TIM1637_Display_Off);
	}
	else
	{
		//0x88开显示
		TIM1637_Write_Cmd(TIM1637_Display_On);
	}
}

//设置亮度
void TIM1637_SetBrightness(uint8_t bright)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	TIM1637_Write_Byte(0x88|bright);
}

//TIM1637初始化
void TIM1637_Init(void)
{
	//检查模拟I2C是否故障或者错误超限
	if((I2C_GPIO_Fault==1)&&(I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num))
	{
		return;
	}
	TIM1637_on_off_cmd(0);//关显示
	TIM1637_SetBrightness(TIM1637_Set_Brightness_normal);//设置亮度，开显示
	TIM1637_Write_Cmd(TIM1637_Address_Mode_Fixed);//写数据到寄存器，固定地址模式
	//清空数码管显示
	for(uint8_t i=0;i<4;i++)
	{
		//情况显示缓存
		TIM1637_Display_Buffer[i]=0xff;
		//发送数据给数码管对应位
		TIM1637_Write_Data(TIM1637_Start_Address+i,TIM1637_Display_Buffer[i]);
	}
	//数码管可以写入标志位置一
	TIM1637_Write_Ok=1;
}

//更新显示内容
void TIM1637_Refresh(void)
{
	if(currenttim-TIM1637_Now>TIM1637_Refresh_Gap)
	{
		//更新时间戳
		TIM1637_Now=currenttim;
	}
}

//检查模拟I2C的错误是否超过阈值，如果超过模拟I2C1将自动重启三次，如果再次错误超过阈值将亮起故障灯提示用户手动处理
void Check_GPIO_Analog_I2C_Funtion(void)
{
	if((I2C_GPIO_Error_Num>=I2C_GPIO_Error_Max_Num)&&(I2C_GPIO_Fault==0))
	{
		//判断是否重启超过最大次数
		if(I2C_GPIO_Restart_Num<I2C_GPIO_Restart_Max_Num)
		{
			//清除错误计数
			I2C_GPIO_Error_Num=0;
			//重启次数加一
			I2C_GPIO_Restart_Num=I2C_GPIO_Restart_Num+1;
			//TIM1637不可写入标志位
			TIM1637_Write_Ok=0;
			//执行重启
			TIM1637_Init();
		}
		else
		{
			//置模拟I2C故障标志位。需要人工处理
			I2C_GPIO_Fault=1;
			//清除错误计数
			I2C_GPIO_Error_Num=0;
			//清除重启次数
			I2C_GPIO_Restart_Num=0;
			//TIM1637不可写入标志位
			TIM1637_Write_Ok=0;
		}
	}
}