#include <reg51.h>
unsigned char code table[]={0x3f,0x06,0x5b,0x4f,0x66
	,0x6d,0x7d,0x07,0x7f,0x6f};
unsigned char count=0;
int0_srv () interrupt 1{
	if(++count==100) count=0;
	P0=table[count/10];
	P2=table[count%10];
}

void main(){
	P0=P2=table[0];
	TMOD=0x06;
	TH0=TL0=0xff;
	ET0=1;
	EA=1;
	TR0=1;
	while(1);
}
