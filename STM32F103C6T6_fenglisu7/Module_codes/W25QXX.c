#include"W25QXX.h"
//SPI FLASH 读缓冲区
uint8_t FLASH_Read_Buffer[256];

//FLASH唤醒
void FLASH_Wakeup(void)
{
	//片选
	FLASH_CS_Low;
	//发送唤醒指令
	SPI_FLASH_Send_byte(W25X_ReleasePowerDown);
	//取消片选
	FLASH_CS_High;
	//等待
	US_Delay(3);
}

//FLASH休眠控制
void FLASH_PowerDown(void)
{
	//片选
	FLASH_CS_Low;
	//发送休眠指令
	SPI_FLASH_Send_byte(W25X_PowerDown);
	//取消片选
	FLASH_CS_High;
	//等待
	US_Delay(3);
}

//FLASH写使能函数
void FLASH_WriteEnable(void)
{
	//片选
	FLASH_CS_Low;
	//发送写使能指令
	SPI_FLASH_Send_byte(W25X_WriteEnable);
	//取消片选
	FLASH_CS_High;
}

//FLASH写失能函数
void FLASH_WriteDisable(void)
{
	//片选
	FLASH_CS_Low;
	//发送写使能指令
	SPI_FLASH_Send_byte(W25X_WriteDisable);
	//取消片选
	FLASH_CS_High;
}

//读取FLASH状态
uint8_t FLASH_Read_SR(void)
{
	uint8_t temp=0;
	//片选
	FLASH_CS_Low;
	//发送读取 指令
	SPI_FLASH_Send_byte(W25X_ReadStatusReg1);
	//接收返回状态字节
	temp=SPI_FLASH_Read_byte();
	//取消片选
	FLASH_CS_High;
	return(temp);
}

//等待FLASH空闲
void FLASH_Wait(void)
{
	//读取FLASH状态
	while(((FLASH_Read_SR())&0x01)==0x01);
}

//写入状态寄存器
void FLASH_Write_SR(uint8_t Byte)
{
	//写使能
	FLASH_WriteEnable();
	//等待非忙
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送写入 指令
	SPI_FLASH_Send_byte(W25X_WriteStatusReg1);
	//写入字节
	SPI_FLASH_Send_byte(Byte);
	//取消片选
	FLASH_CS_High;
}

//FLASH读取数据
void FLASH_Read_Bytes(uint8_t *read_buffer,uint32_t Read_addr,uint16_t num)
{
	uint8_t addr_temp_buff[3];
	//设置地址
	addr_temp_buff[0]=(uint8_t)(Read_addr>>16);
	addr_temp_buff[1]=(uint8_t)(Read_addr>>8);
	addr_temp_buff[2]=(uint8_t)(Read_addr>>0);
	//片选
	FLASH_CS_Low;
	//发送地址
	SPI_FLASH_Send_byte(W25X_ReadData);
	SPI_FLASH_Send_byte(addr_temp_buff[0]);
	SPI_FLASH_Send_byte(addr_temp_buff[1]);
	SPI_FLASH_Send_byte(addr_temp_buff[2]);
	//接收数据
	for(uint16_t i=0;i<num;i++)
	{
		read_buffer[i]=SPI_FLASH_Read_byte();
	}
	//取消片选
	FLASH_CS_High;
}

//FLASH页写入（在一个页内写入）
void FLASH_Write_Page(uint8_t *Write_Buffer,uint32_t Write_addr,uint16_t num)
{
	uint8_t addr_temp_buff[3];
	//设置地址
	addr_temp_buff[0]=(uint8_t)(Write_addr>>16);
	addr_temp_buff[1]=(uint8_t)(Write_addr>>8);
	addr_temp_buff[2]=(uint8_t)(Write_addr>>0);
	//FLASH 写使能
	FLASH_WriteEnable();
	//等待芯片空闲
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送写入指令
	SPI_FLASH_Send_byte(W25X_PageProgram);
	//发送地址
	SPI_FLASH_Send_byte(addr_temp_buff[0]);
	SPI_FLASH_Send_byte(addr_temp_buff[1]);
	SPI_FLASH_Send_byte(addr_temp_buff[2]);
	while(num--)
	{
		SPI_FLASH_Send_byte(*Write_Buffer);
		Write_Buffer++;
	}
	//取消片选
	FLASH_CS_High;
	//等待芯片空闲
	FLASH_Wait();
}

//任意地址跨页连续写入函数
void FLASH_Write(uint8_t *Write_Buffer,uint32_t Write_addr,uint16_t num)
{
	//获取当前页剩下还可以写多少字节
	uint16_t PageByte=256-Write_addr%256;
	//当前页恰好可以全部写完
	if(num<=PageByte)
	{
		PageByte=num;//当前页就只写要写入的
	}
	while(1)
	{
		//写入这一页还能写下的内容
		FLASH_Write_Page(Write_Buffer,Write_addr,PageByte);
		if(num==PageByte)//写入完成
		{
			break;
		}
		else
		{
			Write_Buffer=Write_Buffer+PageByte;//指针移动到下一页的第一个元素
			Write_addr=Write_addr+PageByte;//移动到下一页开始的首地址
			num=num-PageByte;//剩余字节数递减
			if(num>256)
			{
				PageByte=256;//装载这一页要写入的数据
			}
			else
			{
				PageByte=num;//这是最后一页
			}
		}
	}
}

//FLASH擦除整片
void FLAS_Erase_Chip(void)
{
	//FLASH 写使能
	FLASH_WriteEnable();
	//等待芯片空闲
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送整片擦除指令
	SPI_FLASH_Send_byte(W25X_ChipErase);
	//取消片选
	FLASH_CS_High;
	//等待芯片空闲
	FLASH_Wait();
}

//FLASH擦除块 (输入块的编号)
void FLASH_Erase_Block(uint32_t addr)
{
	//转换位实际字节地址 一块64k
	addr=addr*65536;
	//FLASH 写使能
	FLASH_WriteEnable();
	//等待芯片空闲
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送整块擦除指令
	SPI_FLASH_Send_byte(W25X_BlockErase);
	//发送地址
	SPI_FLASH_Send_byte((uint8_t)(addr>>16));
	SPI_FLASH_Send_byte((uint8_t)(addr>>8));
	SPI_FLASH_Send_byte((uint8_t)(addr>>0));
	//取消片选
	FLASH_CS_High;
	//等待芯片空闲
	FLASH_Wait();
}

//FLASH擦除扇区
void FLASH_Erase_Sector(uint32_t addr)
{
	//转换位实际字节地址 一块4k
	addr=addr*4096;
	//FLASH 写使能
	FLASH_WriteEnable();
	//等待芯片空闲
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送整扇区擦除指令
	SPI_FLASH_Send_byte(W25X_SectorErase);
	//发送地址
	SPI_FLASH_Send_byte((uint8_t)(addr>>16));
	SPI_FLASH_Send_byte((uint8_t)(addr>>8));
	SPI_FLASH_Send_byte((uint8_t)(addr>>0));
	//等待芯片空闲
	FLASH_Wait();
}

//FLASH擦除页
void FLASH_Erase_Page(uint32_t addr)
{
	//转换位实际字节地址 一块256B
	addr=addr*256;
	//FLASH 写使能
	FLASH_WriteEnable();
	//等待芯片空闲
	FLASH_Wait();
	//片选
	FLASH_CS_Low;
	//发送整扇区擦除指令
	SPI_FLASH_Send_byte(W25X_PageErase);
	//发送地址
	SPI_FLASH_Send_byte((uint8_t)(addr>>16));
	SPI_FLASH_Send_byte((uint8_t)(addr>>8));
	SPI_FLASH_Send_byte((uint8_t)(addr>>0));
	//等待芯片空闲
	FLASH_Wait();
}