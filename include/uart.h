#ifndef _UART_H_
#define _UART_H_

#define UART1_TX_BUF_SIZE		10
#define UART1_RX_BUF_SIZE		10

typedef struct
{
	unsigned char head;
	unsigned char tail;
}T_Buf_Info;

#ifdef _UART_C_
#ifdef UART1_EN
	T_Buf_Info xdata	uart1_send;
	T_Buf_Info xdata	uart1_rev;
	unsigned char xdata uart1_tx_buf[UART1_TX_BUF_SIZE];
	unsigned char xdata uart1_rx_buf[UART1_RX_BUF_SIZE];
	bit uart1_tx_flag;
#endif
#else
#ifdef UART1_EN
	extern T_Buf_Info xdata	uart1_send;
	extern T_Buf_Info xdata	uart1_rev;
	extern unsigned char xdata uart1_tx_buf[UART1_TX_BUF_SIZE];
	extern unsigned char xdata uart1_rx_buf[UART1_RX_BUF_SIZE];
	extern bit uart1_tx_flag;	
#endif
#endif
#ifndef UART1_EN
	  #define Uart1_PutChar(n)
#endif

#ifdef UART1_EN
void Uart1_PutChar(unsigned char bdat);
void Uart1_Initial(unsigned long int baudrate);
void UART1_ISR(void);
#endif

#endif
