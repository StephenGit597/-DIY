#include"NVIC.h"

void Set_Generall_interrput_priority(void)
{
	AIRCR=NVIC_AIRCR_Preemption_Priority_2_Subpriority_2;
}

void Set_DMA_Channel3_interrput_priority(void)
{
	NVIC->ISER[0]=(NVIC->ISER[0]&0xFFFFDFFF)|(0x1<<13);
	Interrupt_Priority_Config(13,4);
}

void Set_DMA_Channel6_Interrupt_priority(void)
{
	NVIC->ISER[0]=(NVIC->ISER[0]&0xFFFEFFFF)|(0x1<<16);//ÖÐ¶Ï16
	Interrupt_Priority_Config(16,5);
}