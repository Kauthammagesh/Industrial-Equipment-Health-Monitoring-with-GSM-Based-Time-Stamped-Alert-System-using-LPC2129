#include "header.h"

void display_title()
{
 lcd_command(0X80);
 lcd_string("Industrial");
 delay_ms(1000);
 lcd_command(0xC0);
 lcd_string("Equipment");
 delay_ms(1000);
 lcd_command(0x01);
 lcd_command(0x80);
 lcd_string("Health");
 delay_ms(1000);
 lcd_command(0xC0);
 lcd_string("Monitoring");
 delay_ms(1000);
 lcd_command(0x01);
}
