#include "header.h"

void gsm_init()
{
    //uart0_txstr("GSM CHECK\r\n");
    uart0_txstr("AT\r\n");
	delay_ms(100);
	uart0_txstr("AT+CMGF=1\r\n");
	delay_ms(100);
	
}

void gsm_send_sms(float temperature, unsigned char* condition, unsigned char* motor_status, unsigned char hr, unsigned char min, unsigned char sec)
{
	unsigned int temp_int;
	unsigned int temp_dec;
	
	uart0_txstr("AT+CMGS=\"+919342451788\"\r\n");
	delay_ms(100);
	
	uart0_txstr("Industrial Equipment Alert!\r\n");
	uart0_txstr("Temperature: ");
	
	temp_int=(unsigned int)(temperature);
	temp_dec=(unsigned int)((temperature - temp_int)*10);
	
	if(temp_int >= 100)
	{	
    uart0_tx((temp_int/100) + '0');
    }
    if(temp_int >= 10)
	{	
    uart0_tx(((temp_int/10)%10) + '0');
	}
	
   uart0_tx((temp_int%10) + '0');

   uart0_tx('.');
   uart0_tx(temp_dec + '0');
	
   uart0_txstr(" C\r\nCondition: ");
   uart0_txstr(condition);
	
   uart0_txstr("\r\nMotor Status: ");
   uart0_txstr(motor_status);
	
   uart0_txstr("\r\nTime: ");
   uart0_tx((hr / 16) + '0');
   uart0_tx((hr % 16) + '0');
   uart0_tx(':');

   uart0_tx((min / 16) + '0');
   uart0_tx((min % 16) + '0');
   uart0_tx(':');

   uart0_tx((sec / 16) + '0');
   uart0_tx((sec % 16) + '0');

	
	uart0_txstr("\r\n");
	
	uart0_tx(26);
	
	delay_ms(2000);
	
}
