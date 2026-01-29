#include "stc15f2k60s2.h"

#define     PWM_DUTY        4096            //定义PWM的周期，数值为PCA所选择的时钟脉冲个数。
#define     PWM_HIGH_MAX    PWM_DUTY-32     //限制PWM输出的最大占空比。
#define     PWM_HIGH_MIN        32          //限制PWM输出的最小占空比。

#define CCP_S0 0x10                         //P_SW1.4
#define CCP_S1 0x20                         //P_SW1.5
sbit  CCP0      =   P1^1;
sbit  CCP1      =   P1^0;

unsigned int    PWM_high;                   //定义PWM占空比寄存器，即PWM输出高电平的PCA时钟脉冲个数（占空比写入变量）。
unsigned int    PWM_low;                    //定义PWM输出低电平的PCA时钟脉冲个数。
unsigned int    CCAP0_tmp;                  //定义CCAP0重装载影射寄存器。

//========================================================================
// 函数: void PWMn_SetHighReg(unsigned int high)
// 描述: 写入占空比数据。
// 参数: high:  占空比数据，即PWM输出高电平的PCA时钟脉冲个数。
// 返回: 无
// 版本: VER1.0
// 日期: 2009-12-30
// 备注:
//========================================================================
//void PWMn_SetHighReg(unsigned int high)
//{
//    if(high > PWM_HIGH_MAX)     high = PWM_HIGH_MAX;    //如果写入大于最大占空比数据，强制为最大占空比。
//    if(high < PWM_HIGH_MIN)     high = PWM_HIGH_MIN;    //如果写入小于最小占空比数据，则返回错误代码2。
//    CR = 0;                     //停止PCA。
//    PWM_high = high;                        //数据在正确范围，则装入占空比寄存器。
//    PWM_low = PWM_DUTY - high;              //计算并保存PWM输出低电平的PCA时钟脉冲个数。
//    CR = 1;                     //启动PCA。
//}

//========================================================================
// 函数: void PWMn_init(unsigned int high)
// 描述: 初始化程序。
// 参数: high:  初始化占空比数据，即PWM输出高电平的PCA时钟脉冲个数。
// 返回: 无
// 版本: VER1.0
// 日期: 2009-12-30
// 备注:
//========================================================================
void PWMn_init(unsigned int high)
{

}

//========================================================================
// 函数: void PCA_interrupt (void) interrupt 7
// 描述: PCA中断服务程序。
// 参数: 无。
// 返回: 无。
// 版本: VER1.0
// 日期: 2009-12-30
// 备注:
//========================================================================
void PCA_interrupt (void) interrupt 7
{

}

