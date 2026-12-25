#include <LPC21xx.H>

#include "header.h"

#define RBS ((C1GSR>>0)&1)
#define TCS ((C1GSR>>3)&1)
volatile u32 HL=0,CN=0,IND=0;
volatile u32 raw_id;
void can1_init(void)
{
    PINSEL1|=0x40000;

    VPBDIV = 1;

    C1MOD = 1;

    C1BTR = 0x001C001D;

    AFMR = 2;

    C1MOD = 0;
}
void can1_tx(CAN1 v){
        C1TID1=v.id;
        C1TFI1=v.dlc<<16;//Set dlc,rtr=0,ff=0
        if(v.rtr==0){//if data-frame
                C1TDA1=v.byteA;
                C1TDB1=v.byteB;
        }
        else
                C1TFI1|=(1<<30);//rtr=1
        C1CMR=0x21;//select Txbuf1 & start Xmission
        while(TCS==0);
}
volatile  CAN1 r1;
volatile u8 flag=0;
void can1_rx_handler(void) __irq
{
  raw_id=C1RID;
//  r1.id = C1RID;


    r1.dlc = (C1RFS >> 16) & 0x0F;

    r1.rtr = (C1RFS >> 30) & 1;

    if(r1.rtr == 0)
    {
        r1.byteA = C1RDA;
        r1.byteB = C1RDB;

        HL = (r1.byteB >> 19) & 1;
        IND = (r1.byteB >> 20) & 1;
        CN = (r1.byteB >> 21) & 1;

        flag = 1;
    }
        delay_ms(100);
    C1CMR = (1 << 2);

    VICVectAddr = 0;
}

void config_vic_for_can1(void){

                C1IER=1;//En CAN1 Rx Intr
        VICIntSelect&= ~(1<<26);

        VICVectCntl2=26|(1<<5);

        VICVectAddr2=(u32)can1_rx_handler;

        VICIntEnable|=(1<<26);


}
void can1_rx(CAN1 *ptr)
{
    while(RBS==0);

    ptr->id = C1RID;
        //rfs=C1RFS;
    ptr->dlc = (C1RFS >> 16) & 0x0F;

    ptr->rtr = (C1RFS>> 30) & 1;
        if(ptr->rtr==0)
        {
    ptr->byteA = C1RDA;

    ptr->byteB = C1RDB;
         }
    C1CMR = (1 << 2); //rx clear
        //return 1;
}