#ifndef OLED_h
#define OLED_h

//延时函数与时间戳头文件
#include"Systick.h"
//I2C时钟使能头文件
#include"RCC.h"
//I2C寄存器操作头文件
#include"I2C.h"

//SSD1306地址
#define SSD1306_Address 0x3C

//SSD1306操作宏
//显示开关
#define SSD1306_Closedisplay 	0x00,0xAE 
#define SSD1306_OpenDisplay 	0x00,0xAF
//显示电控
//电荷泵
#define SSD1306_SetChargePump 	0x00,0x8D,0x14
//充电周期设置
#define SSD1306_Precharge_DEFAULT    0x00,0xD9,0x22   // Phase2=2, Phase1=2 原厂默认
#define SSD1306_Precharge_DARKFIX    0x00,0xD9,0xF1   // Phase2=15,Phase1=1 低泵压
#define SSD1306_Precharge_FAST       0x00,0xD9,0x11   // Phase2=1, Phase1=1 最高帧率
#define SSD1306_Precharge_STABLE     0x00,0xD9,0x33   // Phase2=3, Phase1=3 
//显示升压器电压
#define SSD1306_SetVoltage_level1 0x00,0xDB,0x00
#define SSD1306_SetVoltage_level2 0x00,0xDB,0x20
#define SSD1306_SetVoltage_level3 0x00,0xDB,0x30
#define SSD1306_SetVoltage_level4 0x00,0xDB,0x40
//显示时钟分频
// SSD1306 0xD5 显示时钟分频
#define SSD1306_Clk_DEFAULT      0x00,0xD5,0x80   // OSCR=8,DIV=1 原厂默认
#define SSD1306_Clk_FAST         0x00,0xD5,0xF0   // OSCR=15,DIV=1 
#define SSD1306_Clk_SLOW         0x00,0xD5,0x83   // OSCR=8,DIV=4 
#define SSD1306_Clk_LOWPOWER     0x00,0xD5,0x40   // OSCR=4,DIV=1
//显示COM引脚设置
//设置显示多路比
#define SSD1306_Multiplex_64     0x00,0xA8,0x3F   // 64
#define SSD1306_MUltiplex_32     0x00,0xA8,0x1F   // 32
//显示扫描模式
#define SSD1306_Com_Alternative 0x00,0xDA,0x12		//64
#define SSD1306_Com_Sequential 	0x00,0xDA,0x02		//32
//显示镜像
#define SSD1306_Seg_NORMAL     0x00,0xA0   // 正常
#define SSD1306_Seg_REMAP      0x00,0xA1   // 左右镜像
//显示模式
#define SSD1306_Display_NORMAL   0x00,0xA6   // 正显
#define SSD1306_Display_INVERSE  0x00,0xA7   // 反显
//设置显示偏移
#define SSD1306_Offset_DEFAULT   0x00,0xD3,0x00   // 默认
#define SSD1306_Offset_UP8       0x00,0xD3,0x08   // 画面向上偏移8行
#define SSD1306_Offset_UP16      0x00,0xD3,0x10   // 画面向上偏移16行
#define SSD1306_Offset_DOWN8     0x00,0xD3,0x38   // 画面向下偏移8行
#define SSD1306_Offset_DOWN16    0x00,0xD3,0x30   // 画面向下偏移16行
//对比度设置
#define SSD1306_CONTRAST_LOW      0x00,0x81,0x3F   // 低亮度
#define SSD1306_CONTRAST_DEFAULT  0x00,0x81,0x7F   // 出厂默认
#define SSD1306_CONTRAST_MEDIUM   0x00,0x81,0xAF   // 中等偏亮
#define SSD1306_CONTRAST_HIGH     0x00,0x81,0xCF   // 
#define SSD1306_CONTRAST_MAX      0x00,0x81,0xFF   // 最亮
//显存地址格式
#define SSD1306_SetAddressMode_Page 0x00,0x20,0x00
#define SSD1306_SetAddressMode_Horizontal 0x00,0x20,0x01
#define SSD1306_SetAddressMode_Vertical 0x00,0x20,0x02

//SSD1306初始化默认设置命令数组
//显示开关
extern const uint8_t init_closedisplay[];//关闭显示
extern const uint8_t init_OpenDisplay[];//打开显示
//显示电控
//电荷泵配置
extern const uint8_t init_SetChargePump[];//打开电荷泵
//预充电周期设置
extern const uint8_t init_PreChargePeriod[];
//设置升压器电压
extern const uint8_t init_SetVoltage[];
//设置显示时钟分频
extern const uint8_t init_clockDivsion[];
//显示引脚设置
extern const uint8_t init_setmultratio[];//设置多路复用比，当前设置64
extern const uint8_t init_SetDisplayPin[];//设置显示引脚COM
//显示模式设置
extern const uint8_t init_displayorientation[];//设置显示方向
extern const uint8_t init_displaymode[];//设置显示模式正显还是反显
extern const uint8_t init_displayoffset[];//设置显示偏移
extern const uint8_t init_contrast[];//设置对比度
//设置显存地址模式
extern const uint8_t init_SetAddressMode[];
//显示屏操作设置
extern const uint8_t init_setcolumlow[];//设置当前操作列低四位
extern const uint8_t init_setcolumhigh[];//设置当前操作列高四位
extern const uint8_t init_setdisplayrow[];//设置显示的起始行
extern const uint8_t init_setrow[];//设置当前操作页

//SDD1306第一次上电标志位
extern uint8_t SSD1306_x_First_On[3];
//屏幕可以写入数据标志位
extern volatile uint8_t SSD1306_x_OK[3];
//屏幕刷新时间戳
extern uint64_t OLED_now;
#define OLED_Refresh_Time 120
//屏幕刷新序号
extern uint8_t OLED_Write_Flag;

//屏幕显示缓存
#define OLED_Display_num 3 //屏幕数量
#define OLED_Display_row 8 //屏幕有多少行(比特为单位)
#define OLED_Display_col 128 //屏幕有多少列(像素点为单位)
#define OLED_Display_Buffer_Size 128*8 //一个屏幕存储空间大小
extern uint8_t OLED_Display_Bufferx[OLED_Display_num][OLED_Display_row][OLED_Display_col];

//数字显示字库 大字体
extern const uint8_t Num_display[10][12];
//小写英文字库 大字体
extern const uint8_t Char_display[26][12];

//SSD1306应用函数
void SSD1306_Init(uint8_t SSD1306_Num);
void SSD1306_Clear_Buffer(uint8_t SSD1306_Num);
//刷新屏幕 （I2C可用 且 没有出现故障）
void SSD1306_Refresh(void);
//检查I2C的错误是否超过阈值，如果超过I2C1将自动重启三次，如果再次错误超过阈值将亮起故障灯提示用户手动处理
void Check_Hardware_I2C_Funtion();


void SSD1306_Draw_Plot(uint8_t row,uint8_t col,uint8_t data);
void SSD1306_Draw_Dot(uint8_t col,uint8_t height);
void Large_Number_Display(uint8_t row,uint8_t col,uint8_t num);
void Char_Display(uint8_t row,uint8_t col,char c);
void SSD1306_Show_Picture(uint8_t start_row,uint8_t start_col,uint8_t length,uint8_t width,uint8_t *data);

#endif