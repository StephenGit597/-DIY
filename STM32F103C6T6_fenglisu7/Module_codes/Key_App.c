#include"Key_App.h"

uint64_t key_now=0;//按键获取时间戳
uint8_t key_1=0;//按键第一次读取到的值
uint8_t key_2=0;//按键第二次读取到的值
uint8_t Key_3=0;//按键稳定后检测值（放下或者变化）
uint8_t key_first_ok=0;//按键第一次扫描完成标志位
uint8_t key_flag=0;//按键按下并且已稳定标志位
uint8_t long_wait_flag=0;//Key2长按等待标志位
uint8_t long_wait_flag_now=0;//Key2长按时间戳
uint8_t key_temp=0;//按键缓冲区
uint8_t key_value=0;//最终扫描得到的按键值

//检测按键函数
uint8_t Key_Scan(void)
{
	//Temp 0 0 0 0 KEY1 KEY2 KEY3 KEY4
	uint8_t temp=0;
	//读取PB12 Key1
	if((GPIOB->GPIOx_IDR&0x00001000)==1)
	{
		temp=(temp<<1)|0x01;
	}
	else
	{
		temp=(temp<<1);
	}
	//读取PB13 Key2
	if((GPIOB->GPIOx_IDR&0x00002000)==1)
	{
		temp=(temp<<1)|0x01;
	}
	else
	{
		temp=(temp<<1);
	}
	//读取PB14 Key3
	if((GPIOB->GPIOx_IDR&0x00004000)==1)
	{
		temp=(temp<<1)|0x01;
	}
	else
	{
		temp=(temp<<1);
	}
	//读取PB15 Key4
	if((GPIOB->GPIOx_IDR&0x00008000)==1)
	{
		temp=(temp<<1)|0x01;
	}
	else
	{
		temp=(temp<<1);
	}
	//判断按键状态
	//后续可以在后面拓展组合按键
	if(temp==0x00)//判定位空
	{
		return(0);
	}
	if(temp==0x80)//判断Key1
	{
		return(1);
	}
	if(temp==0x40)//判断Key2
	{
		return(2);
	}
	if(temp==0x20)//判断Key3
	{
		return(3);
	}
	if(temp==0x10)//判断Key4
	{
		return(4);
	}
	else
	{
		return(Key_None_define);//非定义值
	}
}

//按键功能函数
void key_App_Function(void)
{
	//按键还没有稳定，开始第一次按键值扫描
	if((key_flag==0)&&(key_first_ok==0))
	{
		//获取第一次的按键值
		key_1=Key_Scan();
		//按键第一次扫描完成标志位置1
		key_first_ok=1;
		//记录当前第一次按键扫描时间戳
		key_now=currenttim;
	}
	//按键还没有稳定，在第一次按键扫描完成延时30ms后开始第一次按键值扫描
	if((key_flag==0)&&(key_first_ok==1)&&(currenttim-key_now>30))
	{
		//获取第二次的按键值
		key_2=Key_Scan();
		//清除按键第一次扫描完成标志位，便于下一次扫描
		key_first_ok=0;
	}
	//处理完上一次按键按下稳定结果后，按键再次按下稳定，处理新值
	if((key_flag==0)&&(key_1==key_2)&&(key_1!=0))
	{
		//按键按下并已稳定标志位置1
		key_flag=1;
		//按键值先存入缓冲区
		key_temp=key_1;
	}
	//按键按下并已稳定
	if(key_flag==1)
	{
		//记录按键按下并稳定时间戳
		if(long_wait_flag==0)//如果是第一次检测到S8,S9组合按键长按
		{
			//S8,S9组合长按等待检测标志位置1
			long_wait_flag=1;
			//记录当前S8,S9组合按键时间戳
			long_wait_flag_now=currenttim;
		}
		else//以及开始长按检测
		{
			//按键在长按时间范围内没有变化 判定长按
			if((long_wait_flag==1)&&(currenttim-long_wait_flag_now>2000))
			{
				//判定是否是Key2长按 如果是其它的则判定失败
				if(key_temp==2)
				{
					key_value=5;//KEY2 长按
				}
				//清除长按检测标志位
				long_wait_flag=0;
				//清除按键按下已稳定标志位，方便下次读取
				key_flag=0;
			}
			//检测短按
			Key_3=Key_Scan();
			if(Key_3!=key_temp)//检测到按键值的变化
			{
				//如果检测到是按键放下
				if((Key_3==0)&&(key_temp!=Key_None_define))
				{	
					key_value=key_temp;
				}
				//清除长按检测标志位
				long_wait_flag=0;
				//清除按键按下已稳定标志位，方便下次读取
				key_flag=0;
			}
		}	
	}
	//key_value 可能返回KEY1 KEY2 KEY3 KEY4 未定义值
	//按键动作
	if(key_value==1)//KEY1 短按 //人工检修完成后让机器在次初始化I2C
	{
		//清除按键值，防止重复触发
		key_value=0;
		//清除错误计数
		I2C1_Error_Num=0;
		//清除重启次数
		I2C1_Restart_Num=0;
		//清除I2C故障标志位
		I2C1_Fault=0;
		//I2C1不可用标志位
		I2C1_Init_OK=0;
		//屏幕不可写入标志位
		SSD1306_x_OK[0]=0;
		SSD1306_x_OK[1]=0;
		SSD1306_x_OK[2]=0;
		//执行I2C1 重启
		I2C1_Master_Init(100);
		//关闭所有通道
		TCA9548_Close_All(PCA9548_i2c_address);
		//重新初始化屏幕
		SSD1306_Init(1);//屏幕1
		SSD1306_Init(2);//屏幕2
		SSD1306_Init(3);//屏幕3
	}
	else if(key_value==2)//KEY2 短按  //人工检修完成后让机器再次尝试向八路选线发送数据
	{
		//清除按键值，防止重复触发
		key_value=0;
		//清除错误计数
		UART2_Error_Num=0;
		//清除重启次数
		UART2_Restart_Num=0;
		//清除UART2故障标志位
		UART2_Fault=0;
		//UART2不可用标志位
		UART2_Init_ok=0;
	}
	else if(key_value==3)//KEY3 短按 //人工检修完成后让机器再次初始化模拟I2C（TIM1637）
	{
		//清除按键值，防止重复触发
		key_value=0;
		//清除错误计数
		I2C_GPIO_Error_Num=0;
		//清除重启次数
		I2C_GPIO_Restart_Num=0;
		//清除模拟I2C故障标志位
		I2C_GPIO_Fault=0;
		//清除写入标志位
		TIM1637_Write_Ok=0;
		//执行TIM1637初始化
		TIM1637_Init();
	}
	else if(key_value==4)//KEY4 短按 //重启UATT1
	{
		//清除按键值，防止重复触发
		key_value=0;
		//清除按键值，防止重复触发
		key_value=0;
		//清除错误计数
		UART1_Error_Num=0;
		//清除重启次数
		UART1_Restart_Num=0;
		//清除UART2故障标志位
		UART1_Fault=0;
		//UART2不可用标志位
		UART1_Init_ok=0;
		//清除握手成功标志位
		UART1_Slaver_handshake_status=UART1_Slaver_handshake_status_No;
	}
	else if(key_value==5)//KEY2 长按 执行八路传感器校准
	{
		//清除按键值，防止重复触发
		key_value=0;
		//注意这一步需要手动去执行 操作流程见手册 程序仅处理状态机
		if(Line_Waiking_Dector_calibration==0)//还没有执行校准
		{
			//校准标志位置一
			Line_Waiking_Dector_calibration=1;
			//发送校准指令
			USART2_Send_Control_Data(1,0,0);
		}
		else
		{
			//清除校准标志位
			Line_Waiking_Dector_calibration=0;
		}
	}
	else//未定义值
	{
		//清除按键值，防止重复触发
		key_value=0;
	}
}