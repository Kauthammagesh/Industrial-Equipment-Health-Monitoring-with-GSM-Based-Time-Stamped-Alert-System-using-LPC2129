#include "header.h"

unsigned char abnormal_flag = 0;
unsigned char sms_sent = 0;	
unsigned char hr, min, sec;

int main()
{
  /*----------------- Variable Decalrations ------------------------*/
 float temperature;
 static unsigned int count = 0;
 static unsigned char blink_flag = 0;

  /*----------------- Initialising/ Configuring ------------------------*/
 lcd_init();
 init_i2c();
 init_spi0();
 uart0_config();
 delay_ms(2000);
 gsm_init();
 motor_init();	

 

 /*----------temperature reading and displaying process -------- */ 
 display_title();


 while(1)
 {
  lcd_command(0x80);
  lcd_string("Temp:"); 
	 
  temperature = read_temperature();	
 
  lcd_command(0x86);
  lcd_float(temperature); 
	 
  lcd_command(0xC0);
  rtc();
	
  if(temperature>TEMP_THRESHOLD)
	{
		abnormal_flag = 1;

		motor_on();

		if(sms_sent == 0)
		{
			gsm_send_sms(temperature, "HIGH TEMPERATURE", "ON", hr, min, sec);
			sms_sent = 1;
		}
	}
  else
	{
		abnormal_flag = 0;
 		count         = 0;
        blink_flag    = 0;   
   
		motor_off();

		if(sms_sent == 1)
		{ 
		 gsm_send_sms(temperature, "Back to Normal", "OFF", hr, min, sec);
		 sms_sent = 0;
		}
			
	}
  
  if(abnormal_flag == 1)
  {
		count++;
		if(count>=1)
		{
			count=0;
			blink_flag = !blink_flag;
		}
		
	  lcd_command(0x94);

		if(blink_flag)
		{
			lcd_string("STATUS:ABNORMAL");
		}
		else
		{
		  lcd_string("STATUS:         "); 	
		}
		
	}	
  else
  {
		lcd_command(0x94);
		lcd_string("STATUS:NORMAL");
	}			
		delay_ms(1);
 }
}
