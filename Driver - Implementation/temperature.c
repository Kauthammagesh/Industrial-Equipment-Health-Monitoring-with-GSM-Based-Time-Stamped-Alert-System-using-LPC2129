#include "header.h"

unsigned int Read_ADC_MCP3204(unsigned char channelNo)

{

  unsigned char hByte,lByte;

  unsigned int adcVal=0;

  

  IOCLR0 = CS;	

  spi0(0x06);

  hByte = spi0(channelNo<<6);

  lByte = spi0(0x00);

  IOSET0 = CS;


  adcVal=((hByte&0x0f)<<8)|lByte;

  return adcVal;

}

float read_temperature(void)
{
 unsigned int adcVal;
 float temperature;

 adcVal =  Read_ADC_MCP3204(0);

 temperature = (adcVal * 500.0)/4096.0 ;

 return temperature;
}
