#include"TIM.h"

uint64_t LED1_Now=0;//LED1 闪烁更新时间戳
uint64_t LED2_Now=0;//LED2 闪烁更新时间戳
uint64_t LED3_Now=0;//LED3 闪烁更新时间戳
uint64_t LED4_Now=0;//LED4 闪烁更新时间戳
float LED1_Sin_Function_value=0.0f; //单位s
float LED2_Sin_Function_value=0.0f; //单位s
float LED3_Sin_Function_value=0.0f; //单位s
float LED4_Sin_Function_value=0.0f; //单位s

//输入 目标频率：Feq_PSC 单位10Khz 目标 周期：Target_Period_Num 单位:个
void TIM3_Init_For_Led(uint16_t Feq_PSC,uint16_t Target_Period_Num)
{
	uint8_t Input_Feq=APB1_Clock;//单位Mhz
	//检查APB1时钟分频是否为一 否则输入时钟频率乘2
	if((RCC->RCC_CFGR&0x00000400)==1)//已经分频
	{
		//2倍频
		Input_Feq=Input_Feq*2;
	}
	//判定输入值是否合法
	if((APB1_Clock*100)/Feq_PSC<1)
	{
		return;
	}
	//时基单元初始化
	TIM3->CR1=(TIM3->CR1&0xFFFFFCFF)|TIMx_CR1_Config_CKD_None;
	TIM3->CR1=(TIM3->CR1&0xFFFFFF7F)|TIMx_CR1_Config_ARR_Pre_Enable;
	TIM3->CR1=(TIM3->CR1&0xFFFFFFEF)|TIMx_CR1_Config_Count_Up;
	TIM3->CR1=(TIM3->CR1&0xFFFFFF9F)|TIMx_CR1_Config_Disable_Center_aligned;
	//设置时基单元寄存器
	TIM3->PSC=(uint16_t)(((Input_Feq*100)/Feq_PSC)-1);
	TIM3->ARR=Target_Period_Num-1;
	//PWM初始化
	//CH1
	TIM3->CCMR1=(TIM3->CCMR1&0xFFFFFFF7)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_1_CCR1_preload_Enable;
	TIM3->CCMR1=(TIM3->CCMR1&0xFFFFFF8F)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_1_PWM_Mode_1;
	//CH2
	TIM3->CCMR1=(TIM3->CCMR1&0xFFFF8FFF)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_2_PWM_Mode_1;
	TIM3->CCMR1=(TIM3->CCMR1&0xFFFFF7FF)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_2_CCR2_preload_Enable;
	//CH3 
	TIM3->CCMR2=(TIM3->CCMR2&0xFFFFFFF7)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_3_CCR3_preload_Enable;
	TIM3->CCMR2=(TIM3->CCMR2&0xFFFFFF8F)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_3_PWM_Mode_1;
	//CH4
	TIM3->CCMR2=(TIM3->CCMR2&0xFFFFFFF7)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_4_CCR4_preload_Enable;
	TIM3->CCMR2=(TIM3->CCMR2&0xFFFFFF8F)|TIMx_Capture_Compare_Mode_Register_Output_mode_Compare_4_PWM_Mode_1;
	//CCER _ Enable
	//CH1
	TIM3->CCER=(TIM3->CCER&0xFFFFFFFD)|TIMx_CCER_CC1P_Capture_Compare_1_Polarity_high;
	TIM3->CCER=(TIM3->CCER&0xFFFFFFFE)|TIMx_CCER_CC1E_Capture_Compare_1_Output_Enable;
	//CH2
	TIM3->CCER=(TIM3->CCER&0xFFFFFFDF)|TIMx_CCER_CC2P_Capture_Compare_2_Polarity_high;
	TIM3->CCER=(TIM3->CCER&0xFFFFFFEF)|TIMx_CCER_CC2E_Capture_Compare_2_Output_Enable;
	//CH3
	TIM3->CCER=(TIM3->CCER&0xFFFFFDFF)|TIMx_CCER_CC3P_Capture_Compare_3_Polarity_high;
	TIM3->CCER=(TIM3->CCER&0xFFFFFEFF)|TIMx_CCER_CC3E_Capture_Compare_3_Output_Enable;
	//CH4
	TIM3->CCER=(TIM3->CCER&0xFFFFDFFF)|TIMx_CCER_CC4P_Capture_Compare_4_Polarity_high;
	TIM3->CCER=(TIM3->CCER&0xFFFFEFFF)|TIMx_CCER_CC4E_Capture_Compare_4_Output_Enable;
	//设置CH初始值
	TIM3->CCR1=Target_Period_Num-1;//CH1恒为有效电平 灯上电默认熄灭
	TIM3->CCR2=Target_Period_Num-1;//CH2恒为有效电平 灯上电默认熄灭
	TIM3->CCR3=Target_Period_Num-1;//CH3恒为有效电平 灯上电默认熄灭
	TIM3->CCR4=Target_Period_Num-1;//CH4恒为有效电平 灯上电默认熄灭
	//使能定时器
	TIM3->CR1=(TIM3->CR1&0xFFFFFFFE)|TIMx_CR1_Config_CEN;
}

//获取LED变化值函数
uint16_t Get_Led_CCR(float Sin_Function_value)
{
	return((uint16_t)(44.5f*sin(2*Pi*W*Sin_Function_value)+44.5f));
}