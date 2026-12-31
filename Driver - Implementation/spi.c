#include "header.h"

void init_spi0(void)

{
	
	PINSEL0 |=0X00001500;

    S0SPCCR  = 150;

	S0SPCR  = (1<<MSTR_BIT|Mode_3); 

	IODIR0 |= 1<<7;
}


unsigned char spi0(unsigned char data)

{

   S0SPSR;    
   S0SPDR = data;   
   while(READBIT(S0SPSR,SPIF_BIT)==0); 
   return S0SPDR;    
}

			

