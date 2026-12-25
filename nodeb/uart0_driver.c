#include<lpc21xx.h>
#include<stdio.h>
#include"header.h"
void uart0_init(unsigned int baud)
{
int pclk,result;
if(VPBDIV==0X0)
pclk=15000000;
else if(VPBDIV==0X1)
pclk=60000000;
else if(VPBDIV==0X2)
pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0x5;
U0LCR=0x83;
U0DLL=result&0XFF;
U0DLM=(result>>8)&0XFF;
U0LCR=0X03;
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
//U0THR=data;
while(THRE==0);
U0THR=data;
}
#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
while(RDR==0);
return U0RBR;
}

void uart0_tx_string(char *p)
{
while(*p)
{
uart0_tx(*p);
p++;
}
}
void uart0_integer(unsigned int num)
{
char buff[20];
sprintf(buff,"%d",num);
uart0_tx_string(buff);

}