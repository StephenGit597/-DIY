#include"Systick.h"

//单片机时间戳
volatile uint64_t currenttim=0;

void Systick_Init_For_1ms_Interrupt(void)
{
	SysTick->STK_CTRL=(SysTick->STK_CTRL&0xFFFFFFFB)|STK_CTRL_Config_AHB_Divde_8;
	SysTick->STK_CTRL=(SysTick->STK_CTRL&0xFFFFFFFD)|STK_CTRL_Config_SysTick_exception_request_enable;
	SysTick->STK_LOAD=8999;
	SysTick->STK_CTRL=(SysTick->STK_CTRL&0xFFFFFFFE)|STK_CTRL_Config_Counter_enable;
}

void SysTick_Handler()
{
	currenttim++;
}

void MS_Delay(uint8_t ms)
{
	uint64_t prev=currenttim+ms;
	while(prev>currenttim);
}

void US_Delay(uint8_t us)
{
	for(uint16_t i=0;i<72*us;i++)
	{
		
	}
}