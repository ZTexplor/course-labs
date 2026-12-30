#include <reg51.h>
void UART_Init(void)
{
    SCON = 0x50;
    TMOD |= 0x20;
    TH1 = 0xFD;
    TL1 = 0xFD;
    TR1 = 1;
    EA = 1;
    ES = 1;
}
void UART_ISR() interrupt 4
{
    unsigned char ch;
    if(RI)
    {
        RI = 0;
        ch = SBUF;
        SBUF = ch;
        while(!TI);
        TI = 0;
    }
}

void main(void)
{
    UART_Init();
    while(1)
    {
    }
}

/*
#include<reg51.h>
#define uchar unsigned char

void main(void){
    uchar receiv;
		TMOD |=0x20;
    TH1=TL1=0xfd;
    PCON=0;
    SCON=0x50;
    TR1=1;
		EA=1;
		ES=1;
    while(1){
        while(RI==1){
            RI = 0;
            receiv = SBUF;
            SBUF = receiv;
            while(TI==0);
            TI = 0;
					P3=receiv;
        }
    }
}
*/

