#include"LED_App.h"

//LED1 PA6 TIM3 CH1
void LED1_App_Funtion(void)
{
	if(I2C1_Fault==0)//I2C是否故障
	{
		//保持恒亮
		TIM3->CCR1=LED_Target_Period_Num-1;
	}
	else
	{
		//闪烁
		if(currenttim-LED1_Now>=LED_Refresh_Gap)
		{
			//更新时间戳
			LED1_Now=currenttim;
			//增加时间
			LED1_Sin_Function_value=LED1_Sin_Function_value+LED_Refresh_Gap*0.001f;
			//获取正弦值 输入单位s
			TIM3->CCR1=Get_Led_CCR(LED1_Sin_Function_value);
			//如果刚好一个周期 时间可以回到0 防止无限增加
			if(fabs(LED1_Sin_Function_value-2*Pi)<=Float_Error)
			{
				LED1_Sin_Function_value=0.0f;
			}
		}
	}
}

//LED2 PA7 TIM3 CH2
void LED2_App_Funtion(void)
{
	if(UART2_Fault==0)//八路巡线是否故障
	{
		//保持恒亮
		TIM3->CCR2=LED_Target_Period_Num-1;
	}
	else
	{
		//闪烁
		if(currenttim-LED2_Now>=LED_Refresh_Gap)
		{
			//更新时间戳
			LED2_Now=currenttim;
			//增加时间
			LED2_Sin_Function_value=LED2_Sin_Function_value+LED_Refresh_Gap*0.001f;
			//获取正弦值 输入单位s
			TIM3->CCR2=Get_Led_CCR(LED2_Sin_Function_value);
			//如果刚好一个周期 时间可以回到0 防止无限增加
			if(fabs(LED2_Sin_Function_value-2*Pi)<=Float_Error)
			{
				LED2_Sin_Function_value=0.0f;
			}
		}
	}
}

//LED3 PB0 TIM3 CH3
void LED3_App_Funtion(void)
{
	if(I2C_GPIO_Fault==0)//数码管是否故障
	{
		//保持恒亮
		TIM3->CCR3=LED_Target_Period_Num-1;
	}
	else
	{
		//闪烁
		if(currenttim-LED3_Now>=LED_Refresh_Gap)
		{
			//更新时间戳
			LED3_Now=currenttim;
			//增加时间
			LED3_Sin_Function_value=LED3_Sin_Function_value+LED_Refresh_Gap*0.001f;
			//获取正弦值 输入单位s
			TIM3->CCR3=Get_Led_CCR(LED3_Sin_Function_value);
			//如果刚好一个周期 时间可以回到0 防止无限增加
			if(fabs(LED3_Sin_Function_value-2*Pi)<=Float_Error)
			{
				LED3_Sin_Function_value=0.0f;
			}
		}
	}
}

//LED4 PB1 TIM3 CH4
void LED4_App_Funtion(void)
{
	if(UART1_Fault==0)//串口1是否故障
	{
		//保持恒亮
		TIM3->CCR3=LED_Target_Period_Num-1;
	}
	else
	{
		//闪烁
		if(currenttim-LED4_Now>=LED_Refresh_Gap)
		{
			//更新时间戳
			LED4_Now=currenttim;
			//增加时间
			LED4_Sin_Function_value=LED4_Sin_Function_value+LED_Refresh_Gap*0.001f;
			//获取正弦值 输入单位s
			TIM3->CCR4=Get_Led_CCR(LED4_Sin_Function_value);
			//如果刚好一个周期 时间可以回到0 防止无限增加
			if(fabs(LED4_Sin_Function_value-2*Pi)<=Float_Error)
			{
				LED4_Sin_Function_value=0.0f;
			}
		}
	}
}