#include<reg51.h>
#define uchar unsigned char
char code map[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void main(void){
    uchar receiv;    
    TMOD=0x20;       
    TH1=TL1=0xf4;    
    PCON=0;        
    SCON=0x50;
    TR1=1;
    while(1){
        while(RI==1){
            RI = 0;
            receiv = SBUF;
            SBUF = receiv;
            while(TI==0);
            TI = 0;
            P2 = map[receiv];
        }
    }
}
