#include <lpc21xx.h>
#include "header.h"
#include <stdio.h>

#define SAMPLES 30
#define POT 1
#define S   2
#define TK_HEIGHT 30

unsigned int i;
//unsigned int flag1,flag2,flag3;
unsigned long pot_sum, fuel_sum;
float temp_sum;

float pot_avg = 0, temp_avg = 0, fuel_avg = 0;

unsigned int adc_val, adc_val1;
unsigned int speed, fuel_level, vc;

float vout, temp;

unsigned int distance = 0;

unsigned int pot_data=0, temp_data=0,fuel_data=0;
char str[150];

CAN1 tx;

int main()
{
    IODIR0 |= (1 << 17)|(1<<19)|(1<<20)|(1<<21);
    IOSET0 |= (1 << 17)|(1<<19)|(1<<20)|(1<<21);

    adc_init();
    uart0_init(9600);
    ultra_init();
    can1_init();
        //external intr
        config_hl();
        config_ind();
        config_cn();
            tx.id = 0x010;
        tx.dlc = 8;
        tx.rtr = 0;

    while(1)
    {
        pot_sum = 0;
        temp_sum = 0;
        fuel_sum = 0;
        vc = 0;

        // Temperature calculation
        for(i = 0; i < SAMPLES; i++)
        {
            adc_val = adc_read(POT);

            vout = (adc_val * 3.3) / 1023;
            temp = vout/0.01;

            temp_sum += temp;
        }

        temp_avg = temp_sum / SAMPLES;

        if(temp_avg >= 30)
            IOCLR0 = (1 << 17);

        // Speed calculation
        for(i = 0; i < 30; i++)
        {
            adc_val1 = adc_read(2);

            speed = (adc_val1 * 100) / 1023;

            pot_sum += speed;
        }

        pot_avg = pot_sum /30;

        // Fuel calculation
        for(i = 0; i < SAMPLES; i++)
        {
            distance = get_distance();

            if(distance <= 30)
            {
                fuel_level =((TK_HEIGHT-distance)*100)/TK_HEIGHT;
                fuel_sum += fuel_level;
                vc++;
            }

            delay_ms(60);
        }

        if(vc > 0)
            fuel_avg = fuel_sum / vc;
        else
            fuel_avg = 0;

        // CAN transmission
        pot_data = (unsigned int)pot_avg;
        temp_data = (unsigned int)temp_avg;
        tx.byteA =(pot_data&0xFF)|((pot_data>>8)<<8)|((temp_data&0xFF)<<16)|((temp_data>>8)<<24);
                tx.byteB=(distance&0xFF)|((flag1&0xFF)<<8)|((flag3&0xFF)<<16)|((flag2&0xFF)<<24);


        can1_tx(tx);


        delay_ms(30);
    }
}