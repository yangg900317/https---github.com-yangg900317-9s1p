#ifndef _ADC_H_
#define _ADC_H_

//ADCON定义
#define AST(N)		(N<<7)			//N=0-1，ADC启动，AST=0结束
#define ADIE(N)		(N<<6)			//N=0-1，中断使能
#define ADIF		(1<<5)			//中断标志
#define HTME(N) 	(N<<2)			//N=0-7，采样时间设置，时间为2的HTME次方的时钟周期
#define ADCALE(N)   (N<<1)			//N=0-1，ADC校准使能位，1有效
#define VSEL(N) 	(N)				//N=0-1，选择参考电压 0-内部 1-VDD 

//ADCFGL定义													   
#define ACKD(N)		(N<<5)  		//N=0-7，ADC时钟分频分频倍数=（ACKD+1)
#define ADCHS(N)	(N) 			//N=1-18，ADC通道选择，1-18对应通道0-17

enum 
{
	ADC_REF_INNER  	= 0,
	ADC_REF_VDD  	= 1,
};

enum 
{
	ADC_CH0  		= 1,
	ADC_CH1  		= 2,
	ADC_CH2  		= 3,
	ADC_CH3  		= 4,
	ADC_CH4  		= 5,
	ADC_CH5  		= 6,
	ADC_CH6  		= 7,
	ADC_CH7  		= 8,
	ADC_CH8  		= 9,
	ADC_CH9  		= 10,
	ADC_CH10  		= 11,
	ADC_CH11  		= 12,		
	ADC_CH12  		= 13,
	ADC_CH13  		= 14,
	ADC_CH14  		= 15,
	ADC_CH15  		= 16,
	ADC_CH16  		= 17,
	ADC_CH17  		= 18,
	ADC_VDD  		= 19,
};

#endif