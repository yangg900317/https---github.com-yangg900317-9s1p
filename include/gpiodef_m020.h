#ifndef __GPIODEF_H__
#define __GPIODEF_H__

enum
{
//引脚功能控制寄存器(bit7~5)	
	PU_EN						= 0x80,
	PD_EN						= 0x40,
	OP_EN						= 0x20,	

//引脚复用功能映射表，对应“引脚功能控制寄存器(bit3~0)”	
	HIGH_Z						= 0,					
	INPUT						= 1,          
	OUTPUT						= 2, 
	
//PWM0可选择以下引脚作为PWM0输出引脚                     
	P06_PWM0_SETTING			= 3,
	P14_PWM0_SETTING			= 3,
//PWM1可选择以下引脚作为PWM1输出引脚  	
	P07_PWM1_SETTING			= 3,
	P15_PWM1_SETTING			= 3,
//PWM2可选择以下引脚作为PWM2输出引脚  	
	P10_PWM2_SETTING			= 3,
	P16_PWM2_SETTING			= 3,	
		
	P16_ADC0_SETTING			= 4,
	P15_ADC1_SETTING			= 4,
	P14_ADC2_SETTING			= 4,
	P13_ADC3_SETTING			= 4,
	P12_ADC4_SETTING			= 4,
	P11_ADC5_SETTING			= 4,
	P10_ADC6_SETTING			= 4,
	P07_ADC7_SETTING			= 4,
	P06_ADC8_SETTING			= 4,
	P05_ADC9_SETTING			= 4,
	P04_ADC10_SETTING			= 4,
	P03_ADC11_SETTING			= 4,
	P02_ADC12_SETTING			= 4,
	P01_ADC13_SETTING			= 4,
	P00_ADC14_SETTING			= 4,		
	P17_ADC15_SETTING			= 4,	
	P20_ADC16_SETTING			= 4,
	P21_ADC17_SETTING			= 4,
	
	P20_I2C_SCL_SETTING			= 5,
	P21_I2C_SDA_SETTING			= 5,	
				
	P20_UART1_RX_SETTING		= 3,
	P21_UART1_TX_SETTING		= 3,
	
	P01_XOSCL_OUT_SETTING		= 3,
	P00_XOSCL_IN_SETTING		= 3, 
	
	P17_RESET_SETTING			= 3,
};	

#define  GPIO_Init(reg,val)	reg = val


/******************************************************************************/

#endif
