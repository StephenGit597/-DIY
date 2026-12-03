#include"GPIO.h"

//按键读取引脚初始化
void GPIOB_Pin_12_13_14_15_Init_For_Key(void)
{
	//PIN12 输入上拉 KEY1
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFFF0FFFF)|GPIOx_Port12_Configuration_IN_Pull_up_Pull_dpwn;
	GPIOB->GPIOx_ODR=(GPIOB->GPIOx_ODR&0xFFFFEFFF)|(0x1<<12);
	//PIN13 输入上拉 KEY2
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFF0FFFFF)|GPIOx_Port13_Configuration_IN_Pull_up_Pull_dpwn;
	GPIOB->GPIOx_ODR=(GPIOB->GPIOx_ODR&0xFFFFDFFF)|(0x1<<13);
	//PIN14 输入上拉 KEY3
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xF0FFFFFF)|GPIOx_Port14_Configuration_IN_Pull_up_Pull_dpwn;
	GPIOB->GPIOx_ODR=(GPIOB->GPIOx_ODR&0xFFFFBFFF)|(0x1<<14);
	//PIN15 输入上拉 KEY4
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0x0FFFFFFF)|GPIOx_Port15_Configuration_IN_Pull_up_Pull_dpwn;
	GPIOB->GPIOx_ODR=(GPIOB->GPIOx_ODR&0xFFFF7FFF)|(0x1<<15);
}

//数码管模拟I2C引脚初始化
void GPIOB_Pin_8_9_Init_For_TIM1637(void)
{
	//PB8 DIO
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFFFFFFF0)|GPIOx_Port8_Configuration_OUT_50MHZ_Generall_Push_Pull;
	//PB9 CLK
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFFFFFF0F)|GPIOx_Port9_Configuration_OUT_50MHZ_Generall_Push_Pull;
}

//指示灯模块引脚初始化
void GPIOA_Pin_6_7_GPIOB_Pin_0_1_Init_For_Tim3(void)
{	//PA6复用推挽输出
	GPIOA->GPIOx_CRL=(GPIOA->GPIOx_CRL&0xF0FFFFFF)|GPIOx_Port6_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PA7复用推挽输出
	GPIOA->GPIOx_CRL=(GPIOA->GPIOx_CRL&0x0FFFFFFF)|GPIOx_Port7_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PB0复用推挽输出
	GPIOB->GPIOx_CRL=(GPIOB->GPIOx_CRL&0xFFFFFFF0)|GPIOx_Port0_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PB1复用推挽输出
	GPIOB->GPIOx_CRL=(GPIOB->GPIOx_CRL&0xFFFFFF0F)|GPIOx_Port1_Configuration_OUT_50MHZ_Altertive_Push_Pull;
}

//I2C1引脚初始化
void GPIOB_Pin_6_7_Init_For_I2C1(void)
{
	GPIOB->GPIOx_CRL=(GPIOB->GPIOx_CRL&0x0FFFFFFF)|(0xB<<28);
	GPIOB->GPIOx_CRL=(GPIOB->GPIOx_CRL&0xF0FFFFFF)|(0xB<<24);
}


//串口1引脚初始化
void GPIOA_Pin_9_10_Init_For_UART1(void)
{
	//PA9复用推挽
	GPIOA->GPIOx_CRH=(GPIOA->GPIOx_CRH&0xFFFFFF0F)|GPIOx_Port9_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PA10浮空输入
	GPIOA->GPIOx_CRH=(GPIOA->GPIOx_CRH&0xFFFFF0FF)|GPIOx_Port10_Configuration_IN_Floating;
}

//串口2引脚初始化
void GPIOA_Pin_2_3_Init_For_UART2(void)
{
	//PA2 复用推挽输出
	GPIOA->GPIOx_CRL=(GPIOA->GPIOx_CRL&0xFFFFF0FF)|GPIOx_Port2_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PA3 浮空输入
	GPIOA->GPIOx_CRL=(GPIOA->GPIOx_CRL&0xFFFF0FFF)|GPIOx_Port3_Configuration_IN_Floating;
}

//AFIO TIM2引脚重映射
void TIM2_Pin_Partial_Remap(void)
{
	//部分重映射2
	AFIO->MAPR=(AFIO->MAPR&0xFFFFFFCFF)|AFIO_Remap_and_Debug_TIM2_Partial2_Remap_Enable;
}

//TIM2 CH3 CH4 重映射后的引脚初始化
void GPIOB_Pin_10_11_Init_For_Tim2(void)
{
	//PB10
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFFFFF0FF)|GPIOx_Port10_Configuration_OUT_50MHZ_Altertive_Push_Pull;
	//PB11
	GPIOB->GPIOx_CRH=(GPIOB->GPIOx_CRH&0xFFFF0FFF)|GPIOx_Port11_Configuration_OUT_50MHZ_Altertive_Push_Pull;
}