#include"Flash.h"

void FLASH_Wait_Latency_Init(void)
{
	FLASH->ACR=(FLASH->ACR&0xFFFFFFEF)|FLASH_Config_ACR_Prefetch_Buffer_Enable;
	FLASH->ACR=(FLASH->ACR&0xFFFFFFFC)|FLASH_ACR_Config_Latency_2;
}