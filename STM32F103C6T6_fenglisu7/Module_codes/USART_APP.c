#include"USART_APP.h"
//串口1
//串口1主机和从机握手完成标志位
uint8_t UART1_Slaver_handshake_status=0;
//握手命令（从机发给主机 主机原样发给从机）
uint8_t UART1_handshake_Cmd[3]={UART1_cmd0_head,0x27,UART1_cmd_tail};
//握手后自己和另外一方呼叫的指令
uint8_t UART1_Send_I_am_Fine[3]={UART1_cmd0_head,0x21,UART1_cmd_tail};
//握手后 串口软件看门狗计时时间戳
uint64_t UART1_Wait_I_am_Fine_Now=0;
//握手后 从机发送我还好时间戳
uint64_t UART1_Send_I_am_Fine_Now=0;
uint8_t UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;//指令接收是否完全标志位
uint64_t UART1_cmd_wait_now=0;//指令接收等待时间戳
uint8_t UART1_Cmd_Flag=0;//已识别到的串口帧头标志位

//串口2
uint8_t UART2_cmd_wait_flag=0;//指令接收完全标志位
uint64_t UART2_cmd_wait_now=0;//指令接收等待时间戳
uint8_t UART2_Cmd_Flag=0;//已识别到的串口帧头标志位


//巡线模块数据
//x1,x2,x3,x4,x5,x6,x7,x8
uint8_t Line_Waiking_data=0;
//巡线模块获取数据请求已发送标志位
uint8_t Line_Waiking_Ask=0;
//巡线触发时间戳
uint64_t Line_Waiking_data_Trigger_Now=0;
//巡线模块正在校准标志位
uint8_t Line_Waiking_Dector_calibration=0;
//巡线模块第一次上电标志位
uint8_t Line_Waiking_Dector_First_On=0;
//巡线模块上电时间戳
uint64_t Line_Waiking_Dector_On_Now=0;

//从机发送握手指令
void Slaver_Send_Handshake(void)
{
	if((UART1_Init_ok==1)&&(UART1_Fault==0)&&(UART1_Error_Num<USART1_Error_Max_Num)&&(UART1_Slaver_handshake_status==UART1_Slaver_handshake_status_No))
	{
		//发出从机向主机握手指令
		UART1_Send_Array(UART1_handshake_Cmd,UART1_handshake_Cmd_Length);
	}
}

//从机定时回应主机
void Slaver_send_I_Am_Fine_To_Master(void)
{
	if((UART1_Init_ok==1)&&(UART1_Fault==0)&&(UART1_Error_Num<USART1_Error_Max_Num)&&(currenttim-UART1_Send_I_am_Fine_Now>UART1_Send_I_am_Fine_Gap))
	{
		//更新时间戳
		UART1_Send_I_am_Fine_Now=currenttim;
		//发送我还好指令
		UART1_Send_Array(UART1_Send_I_am_Fine,UART1_Send_I_am_Fine_Cmd_Length);
	}
}

//检验串口1回应超时
void Check_Master_I_Am_Fine_Is_Timeout(void)
{
	if((UART1_Init_ok==1)&&(UART1_Fault==0)&&(UART1_Error_Num<USART1_Error_Max_Num)&&(currenttim-UART1_Wait_I_am_Fine_Now>UART1_Wait_I_am_Fine_Max_Time))
	{
		//更新时间戳
		UART1_Wait_I_am_Fine_Now=currenttim;
		//UART1错误加一
		UART1_Error_Num=UART1_Error_Num+1;
	}
}

//串口1 处理接收数据
void USART1_App(void)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART1_Init_ok==0)||(UART1_Fault==1)||(UART1_Error_Num>=USART1_Error_Max_Num))
	{
		return;
	}
	//串口缓冲区剩余空间
	uint8_t num=0;
	//串口处理数组
	uint8_t UART_process_arrry[UART_process_arrry_Size];
	//串口CRC校验结果
	uint32_t UART1_CRC_Temp1=0;
	uint32_t UART1_CRC_Temp2=0;
	if(UART1_cmd_wait_flag==UART1_Cmd_Receive_Yes)//如果当前状态为指令接收完整状态 寻址下一个指令的帧头 如果还没有，这一步忽略
	{
		//读指针在缓冲区前进寻找下一个指令帧头
		for(uint8_t i=UART1_UART_Receive_Buffer_Read;i%UART_Receive_Buffer_Size<UART1_UART_Receive_Buffer_Write;i=(i+1)%UART_Receive_Buffer_Size)
		{
			//找到帧头 出循环 并记录帧头位置
			if((URAT1_Receive_Buffer[i]==UART1_cmd0_head)||(URAT1_Receive_Buffer[i]==UART1_cmd1_head)||(URAT1_Receive_Buffer[i]==UART1_cmd2_head)||(URAT1_Receive_Buffer[i]==UART1_cmd3_head))
			{
				switch(URAT1_Receive_Buffer[i])
				{
					case UART1_cmd0_head:
					{
						UART1_Cmd_Flag=UART1_cmd0_Flag;
						//表示指令正在接收
						UART1_cmd_wait_flag=UART1_Cmd_Receive_No;
						//记下当前等待时间戳
						UART1_cmd_wait_now=currenttim;
						break;
					}
					case UART1_cmd1_head:
					{
						UART1_Cmd_Flag=UART1_cmd1_Flag;
						//表示指令正在接收
						UART1_cmd_wait_flag=UART1_Cmd_Receive_No;
						//记下当前等待时间戳
						UART1_cmd_wait_now=currenttim;
						break;
					}
					case UART1_cmd2_head:
					{
						UART1_Cmd_Flag=UART1_cmd2_Flag;
						//表示指令正在接收
						UART1_cmd_wait_flag=UART1_Cmd_Receive_No;
						break;
					}
					case UART1_cmd3_head:
					{
						UART1_Cmd_Flag=UART1_cmd3_Flag;
						//表示指令正在接收
						UART1_cmd_wait_flag=UART1_Cmd_Receive_No;
						break;
					}
					default:
					{
						break;
					}
				}
				break;
			}
			UART1_UART_Receive_Buffer_Read=(UART1_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
			//找不到帧头 循环自然退出 此时缓冲区为空
		}
	}
	//判断该条命令是否已经发送完成(判断剩余区域长度是否大于指令本身的长度)
	for(uint8_t j=UART1_UART_Receive_Buffer_Read;j%UART_Receive_Buffer_Size<UART1_UART_Receive_Buffer_Write;j=(j+1)%UART_Receive_Buffer_Size)
	{
		num++;
	}
	//如果已经收到完整cmd0
	if((UART1_Cmd_Flag==UART1_cmd0_Flag)&&(num>=URAT1_cmd0_length))
	{
		//置已完整收到数据标志位
		UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT1_Receive_Buffer[UART1_UART_Receive_Buffer_Read];
			UART1_UART_Receive_Buffer_Read=(UART1_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验
		if(UART_process_arrry[URAT1_cmd1_length-1]==UART1_cmd_tail)
		{
			//主机握手
			if(UART_process_arrry[1]==0x27)
			{
				//置主机握手成功标准位
				UART1_Slaver_handshake_status=UART1_Slaver_handshake_status_Yes;
				//开始计时 检验主机是否还活着
				UART1_Wait_I_am_Fine_Now=currenttim;
			}
			//主机告诉从机主机还活着
			if(UART_process_arrry[1]==0x21)
			{
				//更新时间戳
				UART1_Wait_I_am_Fine_Now=currenttim;
			}
		}
		else//数据格式错误
		{
			UART1_Error_Num=UART1_Error_Num+1;
		}
	}
	//如果已经收到完整cmd1
	if((UART1_Cmd_Flag==UART1_cmd1_Flag)&&(num>=URAT1_cmd1_length))
	{
		//置已完整收到数据标志位
		UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT1_Receive_Buffer[UART1_UART_Receive_Buffer_Read];
			UART1_UART_Receive_Buffer_Read=(UART1_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验与CRC检验
		UART1_CRC_Temp1=Get_CRC(UART_process_arrry,URAT1_cmd1_CRC_length);//CRC校验仅校验帧头，命令位，数据位
		for(uint8_t t=0;t<CRC_Length;t++)
		{
			UART1_CRC_Temp2=(UART1_CRC_Temp2<<8)|UART_process_arrry[URAT1_cmd1_CRC_length+t];
		}
		if((UART1_CRC_Temp1==UART1_CRC_Temp2)&&(UART_process_arrry[URAT1_cmd1_length-1]==UART1_cmd_tail))//校验成功
		{
			//执行业务逻辑
			
		}
		else//数据格式错误
		{
			UART1_Error_Num=UART1_Error_Num+1;
		}
	}
	//如果已经收到完整cmd2
	if((UART1_Cmd_Flag==UART1_cmd2_Flag)&&(num>=URAT1_cmd2_length))
	{
		//置已完整收到数据标志位
		UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT1_Receive_Buffer[UART1_UART_Receive_Buffer_Read];
			UART1_UART_Receive_Buffer_Read=(UART1_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验与CRC检验
		UART1_CRC_Temp1=Get_CRC(UART_process_arrry,URAT1_cmd2_CRC_length);//CRC校验仅校验帧头，命令位，数据位
		for(uint8_t t=0;t<CRC_Length;t++)
		{
			UART1_CRC_Temp2=(UART1_CRC_Temp2<<8)|UART_process_arrry[URAT1_cmd2_CRC_length+t];
		}
		if((UART1_CRC_Temp1==UART1_CRC_Temp2)&&(UART_process_arrry[URAT1_cmd2_length-1]==UART1_cmd_tail))//校验成功
		{
			//执行业务逻辑
			
		}
		else//数据格式错误
		{
			UART1_Error_Num=UART1_Error_Num+1;
		}
	}
	//如果已经收到完整cmd3
	if((UART1_Cmd_Flag==UART1_cmd3_Flag)&&(num>=URAT1_cmd3_length))
	{
		//置已完整收到数据标志位
		UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT1_Receive_Buffer[UART1_UART_Receive_Buffer_Read];
			UART1_UART_Receive_Buffer_Read=(UART1_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验与CRC检验
		UART1_CRC_Temp1=Get_CRC(UART_process_arrry,URAT1_cmd3_CRC_length);//CRC校验仅校验帧头，命令位，数据位
		for(uint8_t t=0;t<CRC_Length;t++)
		{
			UART1_CRC_Temp2=(UART1_CRC_Temp2<<8)|UART_process_arrry[URAT1_cmd3_CRC_length+t];
		}
		if((UART1_CRC_Temp1==UART1_CRC_Temp2)&&(UART_process_arrry[URAT1_cmd3_length-1]==UART1_cmd_tail))//校验成功
		{
			//执行业务逻辑
			
		}
		else//数据格式错误
		{
			UART1_Error_Num=UART1_Error_Num+1;
		}
	}
	//如果等待超时放弃等待 开始继续寻找下一个指令的帧头
	if((currenttim-UART1_cmd_wait_now>UART1_wait_max_time)&&(UART1_Cmd_Flag==UART1_cmd0_Flag)&&((UART1_Cmd_Flag==UART1_cmd1_Flag)||(UART1_Cmd_Flag==UART1_cmd2_Flag)||(UART1_Cmd_Flag==UART1_cmd3_Flag)))
	{
		//可以继续寻找指令起始帧头
		UART1_cmd_wait_flag=UART1_Cmd_Receive_Yes;
		//清除指令等待标志位
		UART1_Cmd_Flag=0;
	}
}

//和八路巡线模块交互
void USART2_APP(void)
{
	//如果没有完成初始化以及错误超限或者已经判定串口2故障将不再传输
	if((UART2_Init_ok==0)||(UART2_Fault==1)||(UART2_Error_Num>=USART2_Error_Max_Num))
	{
		return;
	}
	//串口缓冲区剩余空间
	uint8_t num=0;
	//串口处理数组
	uint8_t UART_process_arrry[UART_process_arrry_Size];
	if(UART2_cmd_wait_flag==UART2_Cmd_Receive_Yes)//如果当前状态为指令接收完整状态 寻址下一个指令的帧头 如果还没有，这一步忽略
	{
		//读指针在缓冲区前进寻找下一个指令帧头
		for(uint8_t i=UART2_UART_Receive_Buffer_Read;i%UART_Receive_Buffer_Size<UART2_UART_Receive_Buffer_Write;i=(i+1)%UART_Receive_Buffer_Size)
		{
			//找到帧头 出循环 并记录帧头位置 
			if(URAT2_Receive_Buffer[i]==UART2_Cmd_Head1) //查看$
			{
				if(URAT2_Receive_Buffer[i+1]==UART2_Cmd_Head2_Data)//第二个参数是D（数字量）
				{
					UART2_Cmd_Flag=UART2_cmd_Data_Flag;
					//表示指令正在接收
					UART2_cmd_wait_flag=UART2_Cmd_Receive_No;
					//记下当前等待时间戳
					UART2_cmd_wait_now=currenttim;
					break;
				}
				if(URAT2_Receive_Buffer[i+1]==UART2_Cmd_Head2_Analog)//第二个参数是A（模拟量）
				{
					UART2_Cmd_Flag=UART2_cmd_Analog_Flag;
					//表示指令正在接收
					UART2_cmd_wait_flag=UART2_Cmd_Receive_No;
					//记下当前等待时间戳
					UART2_cmd_wait_now=currenttim;
					break;
				}
			}
			UART2_UART_Receive_Buffer_Read=(UART2_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
			//找不到帧头 循环自然退出 此时缓冲区为空
		}
	}
	//判断该条命令是否已经发送完成(判断剩余区域长度是否大于指令本身的长度)
	for(uint8_t j=UART2_UART_Receive_Buffer_Read;j%UART_Receive_Buffer_Size<UART2_UART_Receive_Buffer_Write;j=(j+1)%UART_Receive_Buffer_Size)
	{
		num++;
	}
	//如果已经收到完整UART2_cmd_Data指令
	if((UART2_Cmd_Flag==UART2_cmd_Data_Flag)&&(num>=URAT2_cmd_Data_length))
	{
		//置已完整收到数据标志位
		UART2_cmd_wait_flag=UART2_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT2_Receive_Buffer[UART2_UART_Receive_Buffer_Read];
			UART2_UART_Receive_Buffer_Read=(UART2_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验
		if(UART_process_arrry[URAT2_cmd_Data_length-1]==UART2_cmd_tail)
		{
			//读取串口的数字值
			for(uint8_t t=0;t<8;t++)
			{
				if(UART_process_arrry[6+5*t]==1)
				{
					Line_Waiking_data=(Line_Waiking_data<<1)|0x01;
				}
				else
				{
					Line_Waiking_data=(Line_Waiking_data<<1);
				}
			}
			//发送停止发送串口命令
			USART2_Send_Control_Data(0,0,0);
			//清除串口请求已发送标志位
			Line_Waiking_Ask=0;
		}
		else//帧尾校验失败 错误加一
		{
			UART2_Error_Num=UART2_Error_Num+1;
		}
	}
	//如果已经收到完整UART2_cmd_Analog指令
	if((UART2_Cmd_Flag==UART2_cmd_Analog_Flag)&&(num>=UART2_cmd_Analog_Flag))
	{
		//置已完整收到数据标志位
		UART2_cmd_wait_flag=UART2_Cmd_Receive_Yes;
		//搬运到处理数组同时需要跟进串口缓冲区读指针
		for(uint8_t k=0;k<num;k++)
		{
			UART_process_arrry[k]=URAT2_Receive_Buffer[UART2_UART_Receive_Buffer_Read];
			UART2_UART_Receive_Buffer_Read=(UART2_UART_Receive_Buffer_Read+1)%UART_Receive_Buffer_Size;
		}
		//帧尾检验
		if(UART_process_arrry[URAT2_cmd_Analog_length-1]==UART2_cmd_tail)
		{
			//读取串口的模拟值
			
			//发送停止发送串口指令
			USART2_Send_Control_Data(0,0,0);
			//清除串口请求已发送标志位
			Line_Waiking_Ask=0;
		}
		else//帧尾校验失败 错误加一
		{
			UART2_Error_Num=UART2_Error_Num+1;
		}
	}
	//如果等待超时放弃等待 开始继续寻找下一个指令的帧头
	if((currenttim-UART2_cmd_wait_now>UART2_wait_max_time)&&((UART2_Cmd_Flag==UART2_cmd_Data_Flag)||(UART2_Cmd_Flag==UART2_cmd_Analog_Flag)))
	{
		//默认放弃这个指令（置接收完成标志位）继续寻找下一个指令开头
		UART2_cmd_wait_flag=UART2_Cmd_Receive_Yes;
		//清除指令等待标志位
		UART2_Cmd_Flag=0;
	}
}

//发送八路巡线模块命令
void USART2_Send_Control_Data(uint8_t adjust_on,uint8_t digital_on,uint8_t analog_on)
{
	uint8_t send_buf[8] = "$0,0,0#";
	if(adjust_on==1)//校准命令
	{
		send_buf[1] = '1';
	}
	else
	{
		send_buf[1] = '0';
	}
	if(digital_on==1)//模拟值数据
	{
		send_buf[3] = '1';
		
	}
	else
	{
		send_buf[3] = '0';
		
	}
	if(analog_on==1)//数字值数据
	{
		send_buf[5] = '1';
	}
	else
	{
		send_buf[5] = '0';
	}
	//发送命令字节
	UART2_Send_Array(send_buf,strlen((char*)send_buf));
}

//获取八路巡线模块数据
void Ask_Eight_Line_Dector_Function(void)
{
	if(Line_Waiking_Dector_First_On==0)
	{
		Line_Waiking_Dector_On_Now=currenttim;
		if(currenttim-Line_Waiking_Dector_On_Now>=Line_Waiking_Dector_On_Wait_Time)
		{
			//清除第一次上电标志
			Line_Waiking_Dector_First_On=1;
		}
	}
	else
	{
		//发送获取8路巡线模块数据请求（需要保证 串口无故障 初始化完成 错误没有超限 没有在校准状态下完成）
		if((currenttim-Line_Waiking_data_Trigger_Now>=Line_Waiking_data_Trigger_Gap)&&(UART2_Error_Num<USART2_Error_Max_Num)&&(UART2_Init_ok==1)&&(UART2_Fault==0)&&(Line_Waiking_Dector_calibration==0))
		{
			//更新时间戳
			Line_Waiking_data_Trigger_Now=currenttim;
			//检查上一次获取数据是否成功
			if(Line_Waiking_Ask==1)
			{
				//清除标志位
				Line_Waiking_Ask=0;
				//UART错误计数加一
				UART2_Error_Num=UART2_Error_Num+1;
			}
			USART2_Send_Control_Data(0,1,0);//获取数字数据
			Line_Waiking_Ask=1;//请求已发送标志位置一
		}
	}
}

//检查UART1是否错误超限
void Check_UART1_Function(void)
{
	if((UART1_Error_Num>=USART1_Error_Max_Num)&&(UART1_Fault=0))
	{
		//判断是否重启超过最大次数
		if(UART1_Restart_Num<UART1_Restart_Max_Num)
		{
			//清除错误计数
			UART1_Error_Num=0;
			//重启次数加一
			UART1_Restart_Num=UART2_Restart_Num+1;
			//UART1不可用标志位
			UART1_Init_ok=0;
			//清除握手成功标志位
			UART1_Slaver_handshake_status=UART1_Slaver_handshake_status_No;
			//执行重启
			UART1_Init();
		}
		else
		{
			//置UART1故障标志位。需要人工处理
			UART1_Fault=1;
			//清除错误计数
			UART1_Error_Num=0;
			//清除重启次数
			UART1_Restart_Num=0;
			//UART1不可用标志位
			UART1_Init_ok=0;
			//清除握手成功标志位
			UART1_Slaver_handshake_status=UART1_Slaver_handshake_status_No;
		}
	}
}

//检查UART2是的错误超限
void Check_UART2_Function(void)
{
	if((UART2_Error_Num>=USART2_Error_Max_Num)&&(UART2_Fault=0))
	{
		//判断是否重启超过最大次数
		if(UART2_Restart_Num<UART2_Restart_Max_Num)
		{
			//清除错误计数
			UART2_Error_Num=0;
			//重启次数加一
			UART2_Restart_Num=UART2_Restart_Num+1;
			//UART2不可用标志位
			UART2_Init_ok=0;
			//执行重启
			UART2_Init();
		}
		else
		{
			//置UART2故障标志位。需要人工处理
			UART2_Fault=1;
			//清除错误计数
			UART2_Error_Num=0;
			//清除重启次数
			UART2_Restart_Num=0;
			//UART2不可用标志位
			UART2_Init_ok=0;
		}
	}
}