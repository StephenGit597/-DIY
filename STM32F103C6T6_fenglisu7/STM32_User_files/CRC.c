#include"CRC.h"

uint32_t Get_CRC(uint8_t *Array,uint8_t len)
{
	uint32_t temp;
	//¸´Î»CRC
	CRC->CRC_IDR=0xFFFFFFFF;
	CRC->CRC_CR=(CRC->CRC_CR&0xFFFFFFFE)|CRC_CR_Config_RESET;
	for(uint8_t i=0;i<len;i++)
	{
		CRC->CRC_DR=Array[i];
	}
	temp=CRC->CRC_DR;
	return(temp);
}