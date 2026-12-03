/*-----------------------------------*/
/*          Designer:Stephen         */
/*           SWU_AI_2024_1           */
/*-----------------------------------*/
#ifndef STM32F103C8_SysTick_h
#define STM32F103C8_SysTick_h
//必要头文件引用
#include <stdint.h>//C99位宽头文件

/*SysTick寄存器*/
//SysTick基地址常量定义
#define SysTick_BASE 0xE000E010
//SysTick基地址定义
#define SysTick ((Typedef_SysTick *)SysTick_BASE)
typedef struct
{
    volatile uint32_t STK_CTRL;
    volatile uint32_t STK_LOAD;
    volatile uint32_t STK_VAL;
    volatile uint32_t STK_CALIB;
}Typedef_SysTick;

//STK_CTRL
//Enables the counter. When ENABLE is set to 1, the counter loads the RELOAD value from the LOAD register and then counts down
#define STK_CTRL_Config_Counter_enable 0x00000001
//Counting down to zero to asserts the SysTick exception request.
#define STK_CTRL_Config_SysTick_exception_request_enable 0x00000002
//CLKSOURCE: Clock source selection
#define STK_CTRL_Config_AHB_Divde_8 0x00000000
#define STK_CTRL_Config_Processor_clock_AHB 0x00000004
//COUNTFLAG:Returns 1 if timer counted to 0 since last time this was read
#define STK_CTRL_Flag_COUNTFLAG 0x00010000

//STK_LOAD
//RELOAD[23:0]: RELOAD value
//The LOAD register specifies the start value to load into the VAL register when the counter is enabled and when it reaches 0.

//STK_VAL
//CURRENT[23:0]: Current counter value
//Notice:A write of any value clears the field to 0, and also clears the COUNTFLAG bit in the STK_CTRL register to 0.

//STK_CALIB
//TENMS[23:0]: Calibration value
//Indicates the calibration value when the SysTick counter runs on HCLK max/8 as external clock
//SKEW: SKEW flag
#define STK_CALIB_flag_SKEW_flag 0x40000000
//NOREF: NOREF flag
#define STK_CALIB_flag_NOREF_flag 0x80000000

#endif