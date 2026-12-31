#include "header.h"

void motor_init()
{
 IODIR1 |= in1|in2;
 IOSET1 |= in1|in2; 
}
void motor_on()
{
 IOSET1 |= in1;
 IOCLR1 |= in2;
}
void motor_off()
{
 IOSET1 |= in1|in2;
}
