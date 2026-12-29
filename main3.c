#include <LPC21xx.H>
#include "header.h"

int main()
{
    u8 time[30];
    char id[13];
    int i,j;
	char valid[3][13]={
		"4900C8FDDCA0",
		"4900C90233B1",
		"0200105B3C75"
	};
		

    uart0_init(9600);
    i2c_init();

    //set_RTC();
	flag=0;
	init_uart0_intr();

    delay_ms(100);
	IODIR0=1<<17;
	IOSET0=1<<17;
    while(1)
    {
        if(flag == 1)
        {
            for(i=0;i<12;i++)
                id[i] = card[i];

            id[12] = '\0';

            flag = 0;
			for(j=0;j<3;j++)
			{
				if(strcmp(id, valid[j]) ==0)
					break;
			}
			if(j==3)
			{
			uart0_tx_string("Invalid card\r\n");
				IOCLR0=1<<17;
				delay_ms(500);
				IOSET0=1<<17;
			}
			else
			{
				IOSET0=1<<17;
				delay_ms(500);
			}


            print_rtc(time);

            // Transmit RFID number

            uart0_tx_string(id);
            uart0_tx(' ');

            // Transmit date and time

            uart0_tx_string((char *)time);

            uart0_tx_string("\r\n");
        }
    }
}
