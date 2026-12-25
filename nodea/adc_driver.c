#include<lpc21xx.h>
#define done ((ADDR>>31)&1)
void adc_init()
{
PINSEL1=0x15400000;     //Select channel
ADCR=0x00200400;
}
unsigned int adc_read(unsigned int cm)
{
unsigned int res=0;
ADCR|=(1<<cm);
ADCR|=1<<24; //start AtoD coversion
while(done==0);
ADCR^=(1<<24);//off AD
ADCR^=(1<<cm);//Disable the channel
res=(ADDR>>6)&0x3FF;
}