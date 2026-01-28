#ifndef _INTERRUPT_C_
#define _INTERRUPT_C_

/*********************************************************************************************************************/
#include "include/ca51m020_config.h"		
#include "include/ca51m020sfr.h"
#include "include/ca51m020xsfr.h"
#include "include/gpiodef_m020.h"

#include "include/uart.h"
/*********************************************************************************************************************/
void INT2_ISR (void) interrupt 4 
{
#ifdef UART1_EN
	UART1_ISR();
#endif
}

/*********************************************************************************************************************/
#endif
