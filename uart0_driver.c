#include<lpc21xx.h>
#include "header.h"

#define THRE ((U0LSR >> 5)&1)
#define RDR (U0LSR & 1)
#define RDR (U0LSR & 1)

void uart0_init(unsigned int baud){
	int pclk,result=0;
	if(VPBDIV ==0x0)
		pclk=15000000;
	else if(VPBDIV==0x1)
		pclk=60000000;
	else if(VPBDIV==0x2)
		pclk=30000000;
	result=pclk/(16*baud);
	PINSEL0 |=0x5;
	U0LCR=0x83;
	U0DLL=result&0xff;
	U0DLM=(result>>8)&0xff;
	U0LCR=0x03;
}


void uart0_tx(unsigned char data){
	U0THR=data;
	while(THRE==0);
}

void uart0_tx_string(signed char *p){
	while(*p!='\0'){
		U0THR=*p;
		while(THRE==0);
		p++;
	}
}

////void uart0_tx_integer(signed int num){
////	char a[10];
////	int i;
////	if(num < 0){
////		uart0_tx('-');
////		num=-num;
////	}
////	if(num==0){
////		uart0_tx('0');
////		return;
////	}
////	i=0;
////	while(num){
////		a[i]=num%10+48;
////		num=num/10;
////		i++;
////	}
////	for(i=i-1;i>=0;i--)
////		uart0_tx(a[i]);
////}
////	
////void uart0_tx_float(float f)
////{
////    int num;
////
////    if(f < 0)
////    {
////        uart0_tx('-');
////        f = -f;
////    }
////		if(f==0){
////			uart0_tx_string("0.0");
////			return;
////		}
////    num = f;
////    uart0_tx_integer(num);
////    uart0_tx('.');
////
////    num = (f - num) * 10;
////    uart0_tx_integer(num);
////}
////
////unsigned char uart0_rx(void){
////	while(RDR==0);
////	return U0RBR;
////}

//void uart0_rx_string(char *p, int max_size){
//    char ch;
//    int i;
//    for(i = 0; i < max_size; i++){
//        while(RDR == 0);
//        ch = U0RBR;
//        if(ch == '\r'|| ch=='\n')
//            break;
//        uart0_tx(ch);  
//        p[i] = ch;
//    }
//    p[i] = '\0';
//}
//void bcd_uart0(unsigned char value)
//{
//        uart0_tx((value>>4)+'0');
//        uart0_tx((value&0x0f)+'0');
//}

