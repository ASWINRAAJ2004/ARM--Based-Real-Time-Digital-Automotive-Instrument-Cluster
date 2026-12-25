#include<lpc21xx.h>
#include "header.h"
#define ECHO (1<<8)
#define TRIG (1<<9)
void ultra_init()
{
PINSEL0 &=~((3<<16)|(3<<18));
IODIR0|=TRIG;
IODIR0&=~ECHO;
IOCLR0=TRIG;
T0TCR=2;
T0PR=14;
T0TCR=0;
}
void send_pulse()
{
IOCLR0=TRIG;
delay_us(2);
IOSET0=TRIG;
delay_us(10);
IOCLR0=TRIG;
}
int get_distance()
{
u32 d;
send_pulse();
T0TCR=2;
T0TC=T0PC=0;
T0TCR=1;
//while(!(IOPIN0&ECHO))
{
if(T0TC>=38000)
{
T0TCR=0;
return -1;
}
}
T0TC=0;
//while(IOPIN0&ECHO)
{
if(T0TC>=38000)
{
T0TCR=0;
return -1;
}
}
T0TCR=0;
d=T0TC;
return d/58;
}
u32 calculate_fuel_level(int distance)
{
        u32 fuel;
        if(distance<0 || distance>30)
        return 0;

        fuel=((30-distance)*100)/30;
        return fuel;


}

int ultra_read(void)
{
int distance;
distance=get_distance();
if(distance<0)
return -1;
return calculate_fuel_level(distance);
}