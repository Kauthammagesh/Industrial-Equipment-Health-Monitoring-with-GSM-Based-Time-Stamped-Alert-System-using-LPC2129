#include "header.h"

void lcd_init()
{
 IODIR0 |= lcd_d|rs|e;
 lcd_command(0x01);
 lcd_command(0x02);
 lcd_command(0x0C);
 lcd_command(0x28);
}

void lcd_command(unsigned char cmd)
{
 IOCLR0 = lcd_d;
 IOSET0 = (cmd&0xF0)<<4;
 IOCLR0 = rs;
 IOSET0 = e;
 delay_ms(2);
 IOCLR0 = e;

 IOCLR0 = lcd_d;
 IOSET0 = (cmd&0x0F)<<8;
 IOCLR0 = rs;
 IOSET0 = e;
 delay_ms(2);
 IOCLR0 = e;
}

void lcd_data(unsigned char d)
{
 IOCLR0 = lcd_d;
 IOSET0 = (d&0xF0)<<4;
 IOSET0 = rs;
 IOSET0 = e;
 delay_ms(2);
 IOCLR0 = e;

 IOCLR0 = lcd_d;
 IOSET0 = (d&0x0F)<<8;
 IOSET0 = rs;
 IOSET0 = e;
 delay_ms(2);
 IOCLR0 = e;
}

void lcd_string(unsigned char *s)
{
 unsigned char pos = 0;
 while(*s)
 {
  lcd_data(*s++);
  pos++;
  if(pos==16)
  {
  lcd_command(0xC0);
  }
 }
}

void lcd_int(int n)
{
 signed char i=0, arr[10];
 if(n==0)
 {
  lcd_data(n + 48);
 }
 while(n!=0)
 {
   if(n<0)
   {
   n=-n;
   lcd_data('-');
   }
   arr[i++] = n%10;
   n=n/10;
 }
  for(i=i-1; i>=0; i--)
  {
  lcd_data(arr[i]+48);
  }
}

void lcd_float(float f)
{
  unsigned int n = f;
  lcd_int(n);
  lcd_data('.');
  n = (f-n)*100;
  lcd_int(n);
}


