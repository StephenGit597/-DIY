#include"DMA.h"
//SPI DMA传输完成校验位
volatile uint8_t SPI_DMA_Tx_OK=0;
//I2C DMA传输完成标志位
volatile uint8_t I2C_DMA_Tx=0;


//void DMA1_Channel3_Init_for_SPI1(void)
//{
//	//配置传输数据源地址和目的地址数据格式
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFFCFF)|DMA1_CCRx_CHX_Peripheral_Size_8;
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFF3FF)|DMA1_CCRx_CHX_Memory_Size_8;
//	//配置外设地址
//	DMA1_Channel3->CPAR=(uint32_t)&SPI1->SPI_DR;
//	//配置地址递增模式
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFFFBF)|DMA1_CCRx_CHX_Memory_Address_increasing_Enable;
//	//配置传输方向
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFFFEF)|DMA1_CCRx_CHX_Data_Memory_Periphal;
//	//设置优先级
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFCFFF)|DMA1_CCRx_CHX_Priory_middle;
//	//使能中断
//	DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFFFFD)|DMA1_CCRx_CHX_Transfer_Complete_Interrupt_Enable;
//}

void DMA1_Channel6_Init_For_I2C1(void)
{
	//关闭DMA
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFFE);//关闭DMA
	//设置起始数据模式
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFCFF)|DMA1_CCRx_CHX_Peripheral_Size_8;//外设8位位宽
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFF3FF)|DMA1_CCRx_CHX_Memory_Size_8;//存储器8位位宽
	//设置地址递增模式
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFBF);//外设地址不递增
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFF7F)|DMA1_CCRx_CHX_Memory_Address_increasing_Enable;
	//设置DMA模式
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFDF);//不使用循环模式(触发一次，传输一次)
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFBFFF);//不使用存储器到存储器模式
	//设置传输方向
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFEF)|(0x1<<4)|DMA1_CCRx_CHX_Data_Memory_Periphal;
	//使能DMA传输完成中断
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFFD)|DMA1_CCRx_CHX_Transfer_Complete_Interrupt_Enable;//开启DMA传输完成中断使能
	//设置传输优先级
	DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFCFFF)|DMA1_CCRx_CHX_Priory_middle;
}

//void DMA1_Channel3_IRQHandler(void)
//{
//	if(DMA1_ISR&0x00000200)
//	{
//		DMA1_IFCR=(DMA1_IFCR&0xFFFFFDFF)|(0x1<<9);
//		SPI_DMA_Tx_OK=1;
//		//复位ST7735S屏幕CS片选
//		GPIOA->GPIOx_BSRR=(GPIOA->GPIOx_BSRR&0xFFFFFFEF)|GPIOx_Bit_Set_Reset_Register_Port4_Set;
//		//关闭DMA请求
//		SPI1->SPI_CR2=(SPI1->SPI_CR2&0xFFFFFFFD);
//		//关闭DMA
//		DMA1_Channel3->CCRx=(DMA1_Channel3->CCRx&0xFFFFFFFE);
//	}
//}

void DMA1_Channel6_IRQHandler(void)
{
	//检查是否是DMA传输完成引起的中断
	if(DMA1_ISR&0x00200000)
	{
		//清除标志位
		DMA1_IFCR=(DMA1_IFCR&0xFFDFFFFF)|(0x1<<21);
		//清除I2C_DMA传输标志已开启标志位（标志传输成功）
		I2C_DMA_Tx=0;
		I2C1->CR2=(I2C1->CR2&0xFFFFF7FF);//关闭DMA请求
		DMA1_Channel6->CCRx=(DMA1_Channel6->CCRx&0xFFFFFFFE);//关闭DMA
		I2C1->CR1=(I2C1->CR1&0xFFFFFDFF)|(0x1<<9);//发送停止信号
		//DMA传输完成可以对缓存写入
		SSD1306_x_OK[OLED_Write_Flag-1]=1;
		//关闭对应屏幕的I2C通道
		TCA9548_Close_Channel(PCA9548_i2c_address,OLED_Write_Flag);
		//更新下一轮刷屏标志位
		OLED_Write_Flag=(OLED_Write_Flag+1)%3;
	}
}