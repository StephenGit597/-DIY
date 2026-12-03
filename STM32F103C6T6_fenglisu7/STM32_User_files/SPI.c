#include"SPI.h"

void SPI1_Init(void)
{
	//设置外设分频
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFFC7)|SPI_CR1_Config_Baud_rate_4;
	//配置时钟线信号线模式
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFFFD)|SPI_CR1_Config_Clock_idle_high;
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFFFE)|SPI_CR1_Config_Clock_phase_Second;
	//配置主从机模式
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFFBF)|SPI_CR1_Config_Master_configuration;
	//配置NSS（单片机方CS）引脚
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFDFF)|SPI_CR1_Config_Software_slave_management_enable;
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFEFF)|SPI_CR1_Config_Internal_NSS_high;
	//配置数据模式
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFF7F)|SPI_CR1_Config_Frame_format_MSB;
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFF7FF)|SPI_CR1_Config_8_bit_data_frame_format;
	//SPI Enable
	SPI1->SPI_CR1=(SPI1->SPI_CR1&0xFFFFFFDF)|SPI_CR1_Config_SPI_Peripheral_enable;
}

void SPI_Send_Byte(uint8_t Byte)
{
	//先控制片选 
	GPIOA->GPIOx_BSRR=(GPIOA->GPIOx_BSRR&0xFFEFFFFF)|GPIOx_Bit_Set_Reset_Register_Port4_Reset;
	//等待SPI总线空闲
	while(SPI1->SPI_SR&SPI_SR_Flag_Busy_flag);
	SPI1->SPI_DR=Byte;
	while((SPI1->SPI_SR&SPI_SR_Flag_TXE)==0);
	//复位片选
	GPIOA->GPIOx_BSRR=(GPIOA->GPIOx_BSRR&0xFFFFFFEF)|GPIOx_Bit_Set_Reset_Register_Port4_Set;
}

//void SPI_Send_Byte(uint8_t Byte)
//{
//	GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFFEF);
//	for(uint8_t i=0;i<8;i++)
//	{
//		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFFDF);
//		if(Byte&0x80)
//		{
//			GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFF7F)|(0x1<<7);
//		}
//		else
//		{
//			GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFF7F);
//		}
//		GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFFDF)|(0x1<<5);
//		Byte<<=1;
//	}
//	GPIOA->GPIOx_ODR=(GPIOA->GPIOx_ODR&0xFFFFFFEF)|(0x1<<4);
//}

void SPI_FLASH_Send_byte(uint8_t Byte)
{
	
}

uint8_t SPI_FLASH_Read_byte(void)
{
	uint8_t temp=0;
	
	return(temp);
}