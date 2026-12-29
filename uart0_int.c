#include <lpc21xx.h>
#include "header.h"

volatile u8 card[13];
volatile u8 i=0,flag=0;

void UART0_Handler(void) __irq
{
    u8 temp;

    while(U0LSR & 1)
    {
        temp=U0RBR;

        if(flag==0)
        {
            if((temp>='0' && temp<='9') ||
               (temp>='A' && temp<='F') ||
               (temp>='a' && temp<='f'))
            {
                card[i++]=temp;

                if(i==12)
                {
                    card[i]='\0';
                    i=0;
                    flag=1;
                }
            }
            else
            {
                i=0;
            }
        }
    }

    VICVectAddr=0;
}

void init_uart0_intr(void)
{
   // VICIntSelect &= ~(1<<6);
	  VICIntSelect = 0;

    VICVectCntl2=6|(1<<5);

    VICVectAddr2=(u32)UART0_Handler;

    VICIntEnable=(1<<6);

    U0IER=1;
}
