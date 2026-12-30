#include <reg51.h>
sbit RS = P2^0;
sbit RW = P2^1;
sbit E = P2^2;
#define DATAPINS P1 

typedef unsigned int u16;
typedef unsigned char u8;
u8 Disp1[]="Hello World!";
u8 Disp2[]="      000      ";

void delay (unsigned int n){
	int i,j;
	for(i=0;i<n;i++){
		for(j=0;j<=120;j++){
		}
	}
}

void LcdWriteCom(unsigned char com){
	E=0;RS=0;RW=0;
	DATAPINS = com;delay(5);
	E=1;delay(5);
	E=0;
}

void LcdWriteData(unsigned char dat){
	E=0;RS=1;/*this is the bottom to change that we order or write*/RW=0;
	DATAPINS = dat;delay(5);
	E=1;delay(5);
	E=0;
}

void initLcd(){
	LcdWriteCom(0x38);
	LcdWriteCom(0x0c);
	LcdWriteCom(0x06);
	LcdWriteCom(0x01);
	LcdWriteCom(0x80);
}

void main(){
	u8 i;
	initLcd();
	for(i=0; Disp1[i] != '\0';i++){
		LcdWriteData(Disp1[i]);
	}
	LcdWriteCom(0xc0);
	for(i=0; Disp2[i] != '\0';i++){
		LcdWriteData(Disp2[i]);
	}	
	while(1);
}
	