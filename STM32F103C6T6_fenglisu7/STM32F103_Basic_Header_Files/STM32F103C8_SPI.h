/*-----------------------------------*/
/*          Designer:Stephen         */
/*           SWU_AI_2024_1           */
/*-----------------------------------*/
#ifndef STM32F103C8_SPI_h
#define STM32F103C8_SPI_h
//必要头文件引用
#include <stdint.h>//C99位宽头文件

/*SPI部分定义*/
//SPI基地址常量定义
#define SPI1_BASE 0x40013000
#define SPI2_BASE 0x40003800
//SPI基地址定义
#define SPI1 ((Typedef_SPI *)SPI1_BASE)
#define SPI2 ((Typedef_SPI *)SPI2_BASE)
typedef struct
{
    volatile uint32_t SPI_CR1;
    volatile uint32_t SPI_CR2;
    volatile uint32_t SPI_SR;
    volatile uint32_t SPI_DR;
    volatile uint32_t SPI_CRCPR;
    volatile uint32_t SPI_RXCRCR;
    volatile uint32_t SPI_TXCRCR;
    volatile uint32_t SPI_I2SCFGR;
    volatile uint32_t SPI_I2SPR;
}Typedef_SPI;

//----------------------------SPI_CR1------------------------------
//时钟相位
#define SPI_CR1_Config_Clock_phase_first 0x00000000
#define SPI_CR1_Config_Clock_phase_Second 0x00000001
//时钟极性
#define SPI_CR1_Config_Clock_idle_low 0x00000000
#define SPI_CR1_Config_Clock_idle_high 0x00000002
//主从选择
#define SPI_CR1_Config_Slave_configuration 0x00000000
#define SPI_CR1_Config_Master_configuration 0x00000004
//Baud rate control
#define SPI_CR1_Config_Baud_rate_2 0x00000000
#define SPI_CR1_Config_Baud_rate_4 0x00000008
#define SPI_CR1_Config_Baud_rate_8 0x00000010
#define SPI_CR1_Config_Baud_rate_16 0x00000018
#define SPI_CR1_Config_Baud_rate_32 0x00000020
#define SPI_CR1_Config_Baud_rate_64 0x00000028
#define SPI_CR1_Config_Baud_rate_128 0x00000030
#define SPI_CR1_Config_Baud_rate_256 0x00000038
//SPI开关
#define SPI_CR1_Config_SPI_Peripheral_enable 0x00000040
//Frame format
#define SPI_CR1_Config_Frame_format_MSB 0x00000000
#define SPI_CR1_Config_Frame_format_LSB 0x00000080
//Internal slave select
#define SPI_CR1_Config_Internal_NSS_low 0x00000000
#define SPI_CR1_Config_Internal_NSS_high 0x00000100
//Software slave management
#define SPI_CR1_Config_Software_slave_management_enable 0x00000200
//Receive only
#define SPI_CR1_Config_Output_disabled 0x00000400
//Data frame format
#define SPI_CR1_Config_8_bit_data_frame_format 0x00000000
#define SPI_CR1_Config_16_bit_data_frame_format 0x00000800
//CRC transfer next
#define SPI_CR1_Config_no_CRC_phase 0x00000000
#define SPI_CR1_Config_CRC_phase 0x00001000
//Hardware CRC calculation enable
#define SPI_CR1_Config_CRC_calculation_enable 0x00002000
//Output enable in bidirectional mode
#define SPI_CR1_Config_bidirectional_mode_Output_enable 0x00004000
#define SPI_CR1_Config_Bidirectional_data_mode_enable 0x00008000

//--------------------------------SPI_CR2-------------------------------
//DMA ON
#define SPI_CR2_Config_Rx_DMA_enable 0x00000001
#define SPI_CR2_Config_Tx_DMA_enable 0x00000002
//SS output enable
#define SPI_CR2_Config_SS_output_enable 0x00000004
//中断使能
//Error interrupt enable
#define SPI_CR2_Config_Error_interrupt_enable 0x00000020
//RX buffer not empty interrupt enable
#define SPI_CR2_Config_RXNE_interrupt_enable 0x00000040
//Tx buffer empty interrupt enable
#define SPI_CR2_Config_TXE_interrupt_enable 0x00000080

//--------------------------------SPI_SR-------------------------------
#define SPI_SR_Flag_RXNE 0x00000001
#define SPI_SR_Flag_TXE 0x00000002
//Channel side
#define SPI_SR_Flag_Channel_Left_has_to_be_transmitted_or_received 0x00000000
#define SPI_SR_Flag_Channel_Right_has_to_be_transmitted_or_received 0x00000004
#define SPI_SR_Flag_Underrun_occurred 0x00000004
#define SPI_SR_Flag_CRC_error_flag 0x00000010
#define SPI_SR_Flag_Mode_fault 0x00000020
#define SPI_SR_Flag_Overrun_flag 0x00000040
#define SPI_SR_Flag_Busy_flag 0x00000080

//--------------------------------SPI_DR------------------------------
//DR[15:0]: Data register

//--------------------------------SPI_CRCPR------------------------------
//CRCPOLY[15:0]: CRC polynomial register

//--------------------------------SPI_RXCRCR------------------------------
//RXCRC[15:0]: Rx CRC register

//--------------------------------SPI_TXCRCR------------------------------
//RXCRC[15:0]: Tx CRC register

//--------------------------------SPI_I2SCFGR------------------------------
//number of bits per audio channel
#define SPI_I2SCFGR_Config_Channel_length_16 0x00000000
#define SPI_I2SCFGR_Config_Channel_length_32 0x00000001
//Data length to be transferred
#define SPI_I2SCFGR_Config_16_bit_data_length 0x00000000
#define SPI_I2SCFGR_Config_24_bit_data_length 0x00000002
#define SPI_I2SCFGR_Config_32_bit_data_length 0x00000004
//Steady state clock polarity
#define SPI_I2SCFGR_Config_Steady_state_clock_polarity_low 0x00000000
#define SPI_I2SCFGR_Config_Steady_state_clock_polarity_high 0x00000008
//I2S standard selection
#define SPI_I2SCFGR_Config_I2S_Philips_standard 0x00000000
#define SPI_I2SCFGR_Config_MSB_justified_standard 0x00000010
#define SPI_I2SCFGR_Config_LSB_justified_standard 0x00000020
#define SPI_I2SCFGR_Config_PCM_standard 0x00000030
//PCMSYNC: PCM frame synchronization
#define SPI_I2SCFGR_Config_Short_frame_synchronization 0x00000000
#define SPI_I2SCFGR_Config_Long_frame_synchronization 0x00000080
//I2S configuration mode
#define SPI_I2SCFGR_Config_Slave_transmit 0x00000000
#define SPI_I2SCFGR_Config_Slave_receive 0x00000100
#define SPI_I2SCFGR_Config_Master_transmit 0x00000200
#define SPI_I2SCFGR_Config_Master_receive 0x00000300
//I2S Enable
#define SPI_I2SCFGR_Config_I2S_Enable 0x00000400
//外设使用模式
#define SPI_I2SCFGR_Config_SPI_mode_is_selected 0x00000000
#define SPI_I2SCFGR_Config_I2S_mode_is_selected 0x00000800

//--------------------------------SPI_I2SPR------------------------------
//I2SDIV: I2S Linear prescaler bit7-bit0
//Odd factor for the prescaler
#define SPI_I2SPR_Config_real_divider_value_I2SDIV_2 0x00000000
#define SPI_I2SPR_Config_real_divider_value_I2SDIV_2_plus_1 0x00000100
//Master clock output enable
#define SPI_I2SPR_Config_Master_clock_output_disable 0x00000000
#define SPI_I2SPR_Config_Master_clock_output_enable 0x00000200 
//This bit should be configured when the I2S is disabled. It is used only when the I2S is in master mode.
//This bit is not used in SPI mode
#endif