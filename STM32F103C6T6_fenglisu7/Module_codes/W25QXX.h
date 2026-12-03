#ifndef W25QXX_h
#define W25QXX_h

#include"STM32F103C6T6_User.h"

//不同容量存储芯片的声明
#define W25Q80 	0XEF13 	
#define W25Q16 	0XEF14
#define W25Q32 	0XEF15
#define W25Q64 	0XEF16
#define W25Q128	0XEF17
#define W25Q256 0XEF18

//W25QXX 基本功能定义宏
//写入使能类
#define W25X_WriteEnable		0x06 
#define W25X_WriteDisable		0x04 
//读取标志位类
#define W25X_ReadStatusReg1		0x05 
#define W25X_ReadStatusReg2		0x35 
#define W25X_ReadStatusReg3		0x15 
//写入标志位类
#define W25X_WriteStatusReg1    0x01 
#define W25X_WriteStatusReg2    0x31 
#define W25X_WriteStatusReg3    0x11
//读取设置类
#define W25X_ReadData			0x03 
#define W25X_FastReadData		0x0B 
#define W25X_FastReadDual		0x3B
//写入设置类
#define W25X_PageProgram		0x02 
//擦除设置类
#define W25X_PageErase			0x81
#define W25X_BlockErase			0xD8 
#define W25X_SectorErase		0x20 
#define W25X_ChipErase			0xC7
//电源设置类
#define W25X_PowerDown			0xB9 
#define W25X_ReleasePowerDown	0xAB 
//ID信息读取类
#define W25X_DeviceID			0xAB 
#define W25X_ManufactDeviceID	0x90 
#define W25X_JedecDeviceID		0x9F 
//地址控制类
#define W25X_Enable4ByteAddr    0xB7
#define W25X_Exit4ByteAddr      0xE9

//引脚控制宏
#define FLASH_CS_Low 
#define FLASH_CS_High 

/*---------------------------------FLASH控制函数-------------------------*/
//FLASH唤醒休眠控制
void FLASH_Wakeup(void);
void FLASH_PowerDown(void);
//写入使能
void FLASH_WriteEnable(void);
void FLASH_WriteDisable(void);
//等待FLASH空闲
void FLASH_Wait(void);
//FLASH状态读取
uint8_t FLASH_Read_SR(void);
//FLASH状态写入
void FLASH_Write_SR(uint8_t Byte);
//FLASH写控制函数
void FLASH_Write_Page(uint8_t *Write_Buffer,uint32_t Write_addr,uint16_t num);
void FLASH_Write(uint8_t *Write_Buffer,uint32_t Write_addr,uint16_t num);
//FLASH读控制函数
void FLASH_Read_Bytes(uint8_t *read_buffer,uint32_t Read_addr,uint16_t num);
//擦除控制
void FLAS_Erase_Chip(void);
void FLASH_Erase_Block(uint32_t addr);
void FLASH_Erase_Sector(uint32_t addr);
void FLASH_Erase_Page(uint32_t addr);

#endif