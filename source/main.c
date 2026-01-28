#ifndef _MAIN_C_
#define _MAIN_C_
/*********************************************************************************************************************/
#include "include/ca51m020_config.h"		
#include "include/ca51m020sfr.h"
#include "include/ca51m020xsfr.h"
#include "include/gpiodef_m020.h"
#include "include/system_clock.h"

//#include "include/uart.h"
#include "include/adc.h"
#include "include/delay.h"
/*********************************************************************************************************************/
unsigned int task_time_100ms = 0;
unsigned int task_time_1s = 0;
unsigned int task_time_4s = 0; // 4.1s ????????
unsigned int gAD_Value;
  char g_Cin_flag=0;
/*********************************************************************************************************************
	ADC控制例程
**********************************************************************************************************************/

/***********************************************************************************
函数名称： ADC_Init										 	
功能描述： 初始化ADC寄存器（设置ADC时钟、设置采样时间、选择ADC参考电压）
输入参数： 无
返 回 值： 无
***********************************************************************************/
void ADC_Init(void)
{
 	ADCON = AST(0) | ADIE(0) | HTME(7) | ADCALE(1) | VSEL(ADC_REF_INNER);	//设置ADC参考电压为内部1.5V
//	ADCON = AST(0) | ADIE(0) | HTME(7) | ADCALE(0) | VSEL(ADC_REF_VDD);		//设置ADC参考电压为VDD
 	ADCFGL = ACKD(7);
	P06F = P06_ADC8_SETTING;			
	//P16F = P16_ADC0_SETTING;												//设置P1.6为ADC引脚功能
}

/***********************************************************************************
函数名称： Get_AdcValue										 	
功能描述： 获取ADC转换数值
输入参数： channel ADC通道号
返 回 值： ADC值
***********************************************************************************/
unsigned int Get_AdcValue(unsigned char channel)
{
	unsigned int AD_Value;
	
	ADCFGL = (ADCFGL&0xE0) | ADCHS(channel);		//选择ADC通道
	ADCON |= AST(1);								//启动ADC转换
	while(!(ADCON & ADIF));							//等待ADC转换完成
	ADCON |= ADIF;									//清除ADC中断标志
	AD_Value = ADCDH*256 + ADCDL;					//读取AD值
	AD_Value >>= 4;		
	
	return AD_Value;
}

/*********************************************************************************************************************/

void LVD_ResetMode(unsigned char val)
{
	switch(val)
	{
		case 0:PWCON |= 0x08; LVDCON = 0xE0;break;	//2.1V
		case 1:PWCON &=~0x08; LVDCON = 0xE0;break;	//2.7V
		case 2:PWCON &=~0x08; LVDCON = 0xE1;break;	//3.3V
		case 3:PWCON &=~0x08; LVDCON = 0xE2;break;	//3.7V
		case 4:PWCON &=~0x08; LVDCON = 0xE3;break;	//4.2V
	}
}

void System_Init(void)
{
	LVD_ResetMode(1);				//开启LVD，设置为低电压复位模式，检测电压：0-2.1V	 1-2.7V	 2-3.3V	  3-3.7V   4-4.2V 
#ifdef SYSCLK_8MHZ					
	CKDIV = 0;						//系统时钟8MHz
#else
	CKDIV = 1;						//系统时钟4MHz
#endif	
#ifdef UART1_EN
	Uart1_Initial(UART1_BAUTRATE);
#endif	
}

#define INT_TIME			1000	//定时时间，单位为us

#define	TH_VAL				(unsigned char)((0x2000 - (INT_TIME*(FOSC/1000))/12000)>>5)
#define	TL_VAL				(unsigned char)((0x2000 - (INT_TIME*(FOSC/1000))/12000)&0x1F)

void TIMER0_ISR (void) interrupt 1 	//每1ms产生中断
{
	TH0 = TH_VAL;
	TL0 = TL_VAL;
	
task_time_100ms++;
 

//	P03 = ~P03;
}

void Timer0_Init(void)
{
	TMOD = (TMOD&0xFC)|0x00; 		//模式选择: 定时器0，模式0。
	TH0 = TH_VAL;    				//高8位装初值
	TL0 = TL_VAL;    				//低8位装初值
	
	TR0 = 1;       					//定时器0使能  
	ET0 = 1;       					//定时器0中断使能
	
//	PT0 = 1;       					//设置定时器0中断优先级为高优先级	
}

void UserOpenDSGTask100ms()
{
	
	
}

void ChgDetect_Task100ms(void)
{
    unsigned char i = 0;
             
   
    static unsigned char s_SwOnCnt = 0;
    static unsigned char s_swOffCnt = 0;

    
    if (P20 == 0)
    {

        s_swOffCnt = 0;
        s_SwOnCnt++;
        if (s_SwOnCnt >= 3)
        {
            g_Cin_flag = 1;
            
            s_SwOnCnt = 0;
            
        }
    }
    else
    {
        s_SwOnCnt = 0;
        s_swOffCnt++;
        if (s_swOffCnt >= 3)
        {
            
            g_Cin_flag = 0;
            s_swOffCnt = 0;
           
            
        }
    } 
		
		
} 


void UserCloseDSGTask100ms()
{
    static unsigned char distemp = 0;
    static unsigned char s_SwOnCnt = 0;
    static unsigned char s_swOffCnt = 0;
  static unsigned char g_key_opendsg_flag = 0;
 
   
    
    if (P21 == 0)
    {
       
        s_swOffCnt = 0;
        s_SwOnCnt++;
        if (s_SwOnCnt >= 20)
        {
            s_SwOnCnt = 0;

            if (g_key_opendsg_flag == 0)
            {
                g_key_opendsg_flag = 1;
 
            }
        }
    }
    else
    {
        
        s_SwOnCnt = 0;
        s_swOffCnt++;
        if (s_swOffCnt >= 3)
        {
            s_swOffCnt = 0;
            if (g_key_opendsg_flag == 1)
            {
                g_key_opendsg_flag = 0;
            }
        }
    }
 
}

// 100ms ????
void TASK_1(void)            // ????1
{ 
	gAD_Value = Get_AdcValue(ADC_CH8);	
	//ChgDetect_Task100ms();
	//UserCloseDSGTask100ms();
	
}

void main(void)
{
	System_Init();

	P07F=OUTPUT;
	P07=1;
	P10F=OUTPUT;
	P10=1;	
//	P20F = INPUT;					// sw
//	P21F = INPUT;					// chgin
	 Timer0_Init();
	ADC_Init();			//初始化ADC
		EA = 1;				//开全局中断
	while(1)
	{	
		if (task_time_100ms >= 100) // 100ms????
		{
			task_time_100ms = 0;
			TASK_1();
		}
 
	}
}
#endif
