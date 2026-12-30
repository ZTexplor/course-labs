#include <reg51.h>

char st[]={0x09,0x08,0x0c,0x04,0x06,0x02,0x03,0x01};

//char st[]={0x01,0x03,0x02,0x06,0x04,0x0c,0x08,0x09};

void delay(int n)
{
	int i,j;
	for(i=1;i<n;i++){
		for(j=0;j<=120;j++);
	}
}

void stepper()
{
	int i=0;
	for(i=0;i<8;i++){
		P2=st[i];
		delay(500);
	}
}

void restepper()
{
	int i=7;
	for(i=7;i>=0;i--){
		P2=st[i];
		delay(500);
	}
}

void main()
{
	while(1)
		restepper();
}