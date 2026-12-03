#ifndef LCD_h
#define LCD_h

#include"STM32F103C6T6_User.h"

extern const uint8_t gImage_data_buffer[21528];

//显示模式
#define USE_HORIZONTAL 2
/*
0 竖屏模式
1 横屏模式
2 竖屏翻转
3 横屏翻转
*/

void ST7735S_Write_cmd(uint8_t cmd);
void ST7735S_Write_data(uint8_t dat);
void ST7735S_Init(void);
void LCD_Address_Set(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);

void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t color);
void LCD_Fill(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t color);
void LCD_DrawLine(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t color);
void LCD_DrawRectangle(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color);
void LCD_ShowPicture(uint16_t x_start,uint16_t y_start,uint16_t length,uint16_t width,const uint8_t picture[]);
void LCD_DMA_Show_Picture(uint16_t x_start,uint16_t y_start,uint16_t length,uint16_t width,uint8_t *picture);

#endif
/*引脚使用：
PA5 SCK 时钟
PA7 MOSI 主机发
PA4 软件片选
PB13 DC/命令数据选择位
PB14 BLK LCD屏幕背光板开关
PB15 RES 屏幕复位
*/


/*ST7735SLCD命令表
---------------------开关休眠类-------------------
软件复位(执行后需等待 120ms) 01h 
进入睡眠模式(关闭振荡器) 10h
退出睡眠模式(开启振荡器,执行后需等待 120ms) 11h
关闭空闲模式 38h
开启空闲模式 39h
关闭显示 28h
开启显示 29h
void LCD_Fill(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end,uint16_t color)
---------------------电源控制与Gamma校正----------
电源控制 1 C0h 参数Byte1 0 0 0 VRH[4:0] 灰度电压发生器电压 16中等 参数Byte2 AVDD电压的驱动电流能力 参数Byte3 VGH与VGL电压的驱动电流能力
电源控制 2 C1h 参数Byte1 0 0 0 0 0 BT[2:0] 升压倍率选择（010 011）
电源控制 3 C2h 参数Byte1 0 0 0 0 0 APA[2:0] 像素电流 参数Byte2 0 0 0 0 0 DCA[2:0]内部充电泵分频（越大越慢）
电源控制 4 C3h 参数Byte1 0 0 0 0 0 APB[2:0] 空闲模式 参数Byte2 0 0 0 0 0 DCB[2:0]空闲模式内部充电泵分频（越大越慢）
电源控制 5 C4h 参数Byte1 0 0 0 0 0 APC[2:0] 部分显示模式下运放电流档（011建议） 参数Byte2 0 0 0 0 0 DCC[2:0] 部分模式内部充电泵分频（越大越慢）
VCOM 控制 1 C5h 参数Byte1 0 VCOMH[6:0] (0x20~0x3F) 公共电极电压的正向峰值
正极性偏移 Gamma 校正设置 E0h 
VRFOP[5:0]  V0（最高电压）     参数：1 1 调节值 N 数值越大该灰阶电压越高
VOSOP[5:0]  V63（最低电压）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PKOP[5:0]   V3（临近暗部）     参数：1 1 调节值 N 数值越大该灰阶电压越高
PK1P[5:0]	V6（中低灰阶）     参数：1 1 调节值 N 数值越大该灰阶电压越高
PK2P[5:0]	V11（中灰偏低）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK3P[5:0]	V19（中间灰阶）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK4P[5:0]	V27（中灰偏高）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK5P[5:0]	V36（中高灰阶）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK6P[5:0]	V44（高亮区域）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK7P[5:0]	V52（极高亮）      参数：1 1 调节值 N 数值越大该灰阶电压越高
PK8P[5:0]	V57（极亮过渡）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK9P[5:0]	V60（最亮附近）    参数：1 1 调节值 N 数值越大该灰阶电压越高
SELVOP[5:0]	V0 的细分选择      参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV1P[5:0]	V1 的细分选择      参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV62P[5:0]	V62 的细分选择 参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV63P[5:0]	V63 的细分选择 参数：1 1 调节值 N 数值越大该灰阶电压越高

负极性偏移 Gamma 校正设置 E1h 
VRFOP[5:0]  V0（最高电压）     参数：1 1 调节值 N 数值越大该灰阶电压越高
VOSOP[5:0]  V63（最低电压）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PKOP[5:0]   V3（临近暗部）     参数：1 1 调节值 N 数值越大该灰阶电压越高
PK1P[5:0]	V6（中低灰阶）     参数：1 1 调节值 N 数值越大该灰阶电压越高
PK2P[5:0]	V11（中灰偏低）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK3P[5:0]	V19（中间灰阶）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK4P[5:0]	V27（中灰偏高）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK5P[5:0]	V36（中高灰阶）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK6P[5:0]	V44（高亮区域）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK7P[5:0]	V52（极高亮）      参数：1 1 调节值 N 数值越大该灰阶电压越高
PK8P[5:0]	V57（极亮过渡）    参数：1 1 调节值 N 数值越大该灰阶电压越高
PK9P[5:0]	V60（最亮附近）    参数：1 1 调节值 N 数值越大该灰阶电压越高
SELVOP[5:0]	V0 的细分选择      参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV1P[5:0]	V1 的细分选择      参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV62P[5:0]	V62 的细分选择 参数：1 1 调节值 N 数值越大该灰阶电压越高
SELV63P[5:0]	V63 的细分选择 参数：1 1 调节值 N 数值越大该灰阶电压越高

设置伽玛曲线 26h 芯片内部的 4 条预置 Gamma 曲线中，挑选一条作为当前的显示输出特性
参数Byte1 0 0 0 0 曲线4选择位 曲线3选择位 曲线2选择位 曲线1选择位 有且只能选择一个

---------------------通讯模式与色彩像素
设置接口像素颜色格式 3Ah 参数Byte1 0 0 0 0 IFPF[3:0]
03h	0011	4K 色	RGB (4-4-4)
05h	0101	65K 色	RGB (5-6-5)
06h	0110	262K 色	RGB (6-6-6)
设置液晶反转控制 B4h
参数Byte1 0 0 0 0 正常模式 空闲模式 部分模式 0
0	行反转 水平相邻行极性相反，功耗低
1	帧反转	整帧极性统一，下一帧翻转，功耗高

---------------------显示模式类-------------------
关闭反转显示 20h
开启反转显示 21h
设置正常模式帧率 B1h
参数Byte1 0 0 0 0 RTN[3:0]分频系数（行扫描速度）
参数Byte2 0 0 0 0 0 FPA[5:0]一帧前等待时间 40-50
参数Byte3 0 0 0 0 0 BPA[5:0]一帧后等待时间 40-50
设置空闲模式帧率 B2h
参数Byte1 0 0 0 0 RTN[3:0]分频系数（行扫描速度）
参数Byte2 0 0 0 0 0 FPB[5:0]一帧前等待时间 40-50
参数Byte3 0 0 0 0 0 BPB[5:0]一帧后等待时间 40-50
设置部分模式帧率 B3h
参数Byte 1	D7~D4 = 0（固定） RTNC[3:0]	帧反转下的分频系数
参数Byte 2	D7~D6 = 0（固定） FPC[5:0]	帧反转下的前廊长度（推荐 40~50）
参数Byte 3	D7~D6 = 0（固定） BPC[5:0]	帧反转下的后廊长度（推荐 40~50)
参数Byte 4	D7~D4 = 0（固定） RTND[3:0]	帧反转下的分频系数
参数Byte 5	D7~D6 = 0（固定） FPD[5:0]	帧反转下的前廊长度（推荐 40~50）
参数Byte 6	D7~D6 = 0（固定） BPD[5:0]	帧反转下的后廊长度（推荐 40~50)
开启部分显示模式 12h
开启正常显示模式 13h
设置部分显示区域 30h
Byte 1	PSL[15:8]	起始行地址的高 8 位（通常为 0x00）
Byte 2	PSL[7:0]	起始行地址的低 8 位
Byte 3	PEL[15:8]	结束行地址的高 8 位（通常为 0x00）
Byte 4	PEL[7:0]	结束行地址的低 8 位
关闭撕裂效果 34h
开启撕裂效果 35h 参数Byte1: 0 0 0 0 0 0 0 TEOM(0:仅 V 消隐,1:V + H 消隐)
读取显示状态 09h(命令写入)
读取参数1	读取	虚拟读取 	忽略
读取参数2	读取	状态字节 1	
读取参数3	读取	状态字节 2	
读取参数4	读取	状态字节 3	
读取参数5	读取	状态字节 4	

Byte2 
D7	BSTON 升压器状态
D6	MY 行地址顺序
D5	MX 列地址顺序
D4	MV 行/列交换
D3	ML 扫描地址顺序
D2	RGB RGB/BGR 顺序
D1	MH 水平顺序
D0	保留
Byte3
D7	保留
D6-D4	IFPF[2:0] 接口像素格式
D3	IDMON 空闲模式状态
D2	PTLON 部分模式状态
D1	SLPOUT 睡眠模式状态
D0	NORON 显示模式状态
Byte4
D7	ST15 垂直滚动状态
D6	ST14 水平滚动状态
D5	INVON 反转状态
D4	ST12 全部像素开启
D3	ST11 全部像素关闭
D2	DISON 显示开关状态
D1	TEON 撕裂效果状态
D0	GCS2 Gamma 曲线选择位 2
Byte5
D7-D6	GCS[1:0] Gamma 曲线选择位
D5	TELOM 撕裂效果模式
D4-D0 保留

---------------------地址操作与显存读写-----------
设置显存数据扫描控制与颜色控制 36h
位 (Bit)	功能
D7	MY	行地址（Y）扫描方向	0：递增	1：递减
D6	MX	列地址（X）扫描方向	0：递增	1:递减
D5	MV	行列地址交换	0:正常	1:交换
D4	ML	垂直刷新方向	0:从上到下	1:从下到上
D3	RGB	颜色通道顺序	0:RGB 顺序（红绿蓝）	1:BGR 顺序（蓝绿红）
D2	MH	水平刷新方向	0:从左到右	1:从右到左
D1	0
D0	0
开始写入显示 RAM 2Ch 
芯片锁定在数据接收,保持 CS低，芯片会把收到每个字节都作像素数据，并依次写入GRAM的当前位置。直到拉高或发送其他命令，才退出
开始读取显示 RAM 2Eh
CS保持低，可以一直读数据，芯片不断地把 GRAM 数据读出，直到拉高 CS
设置列地址范围 2Ah
Byte 1	XS[15:8]	起始列地址高 8 位
Byte 2	XS[7:0]	    起始列地址低 8 位
Byte 3	XE[15:8]	结束列地址高 8 位
Byte 4	XE[7:0]	    结束列地址低 8 位
设置行地址范围 2Bh
Byte 1	YS[15:8]	起始行地址高 8 位
Byte 2	YS[7:0]		起始行地址低 8 位
Byte 3	YE[15:8]	结束行地址高 8 位
Byte 4	YE[7:0]		结束行地址低 8 位



*/