#ifndef _UART_C_
#define _UART_C_

#include "include/ca51m020_config.h"		
#include "include/ca51m020sfr.h"
#include "include/ca51m020xsfr.h"
#include "include/gpiodef_m020.h"

#include "include/uart.h"
#include <stdarg.h>
#include <stdio.h>
/*********************************************************************************************************************/
/*********************************************************************************************************************/
//注意： 以下波特率参数对应主时钟为8MHz，如选择另外的主时钟频率，参数须重新计算(详细可参阅用户手册上的相关设置描述”)。
//如果所设置的波特率不在表格中，可自行添加。
code unsigned long int BR_TAB[]=
{
	4800,
	9600,
	19200,
	38400,
	57600,
	115200,
};

code unsigned int BR_SET_TAB[][2]=
{
#ifdef SYSCLK_8MHZ
	{52 ,31},
	{26 ,31},
	{13 ,31},
	{8  ,25}, 
	{5  ,27},
	{3  ,22},	
#else 		
	{26 ,31},
	{13 ,31},
	{8  ,25},
	{4  ,25}, 	
	{3  ,22},	
	{5  , 6}, 
#endif
};

#ifdef UART1_EN
void Uart1_Initial(unsigned long int baudrate)
{
	unsigned int value_temp;
	unsigned char i;

	uart1_send.head=0;
	uart1_send.tail=0;
	uart1_rev.head=0;
	uart1_rev.tail=0;
	uart1_tx_flag=0;

	for(i=0;i<sizeof(BR_TAB)/4;i++)
	{
		if(baudrate == BR_TAB[i])
		{
			value_temp = 0x400 - BR_SET_TAB[i][0];
			UDCKS1 = 0x80 | BR_SET_TAB[i][1]; 
			break;
		}
	}
	if(i == sizeof(BR_TAB)/4) return;	//如果所设置的波特率不在表格中，可自行添加。

	GPIO_Init(P20F,P20_UART1_RX_SETTING);
	GPIO_Init(P21F,P21_UART1_TX_SETTING);

	S1RELH = (unsigned char)(value_temp>>8);
	S1RELL = (unsigned char)(value_temp);
	
	S1CON = 0xD0;
	INT2EN = 1;		
}
void Uart1_PutChar(unsigned char bdat)
{
	unsigned char free_space;
	unsigned char tail_tmp;
	while(1)
	{		
		tail_tmp = uart1_send.tail;
		if(uart1_send.head < tail_tmp)
		{
			free_space = tail_tmp - uart1_send.head;
		}
		else
		{
			free_space = UART1_TX_BUF_SIZE + tail_tmp - uart1_send.head;
		}		
		if(free_space > 1)
		{
			INT2EN = 0; 
			uart1_send.head++;
			uart1_send.head %= UART1_TX_BUF_SIZE;
			uart1_tx_buf[uart1_send.head] = bdat;
			if(!uart1_tx_flag)
			{
				INT2EN = 1;
				uart1_send.tail++;
				uart1_send.tail %= UART1_TX_BUF_SIZE;		
				S1BUF = uart1_tx_buf[uart1_send.tail];				
				uart1_tx_flag = 1;		
			}
			else
			{
				INT2EN = 1;	
			}			
			break;
		}
	}
}
void UART1_ISR(void)
{
	if(S1CON & 0x01)
	{
		S1CON = (S1CON&~(0x03))|0x01;			 
		uart1_rev.head++;
	   	uart1_rev.head %= UART1_RX_BUF_SIZE;
		uart1_rx_buf[uart1_rev.head]=S1BUF;
	}
	if(S1CON & 0x02)
	{
		S1CON = (S1CON&~(0x03))|0x02;	
		if(uart1_send.head!=uart1_send.tail)
		{
			uart1_send.tail++;
			uart1_send.tail %= UART1_TX_BUF_SIZE;
			S1BUF = uart1_tx_buf[uart1_send.tail];				
		}
		else
		{
			uart1_tx_flag=0;
		}		
	}
}
#endif

/*********************************************************************************************************************/
#endif