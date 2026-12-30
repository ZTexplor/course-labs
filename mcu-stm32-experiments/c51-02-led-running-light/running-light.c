#include "reg52.h"        
typedef unsigned int u16; 
typedef unsigned char u8;

u8 table[8]={0xfe,0xfd,0xfb,0xf7,0xef,0xdf,0xbf,0x7f};
void delay(u16 i)
{
    while(i--);
}

void main()
{
    u8 i;
    while(1)
    {
        for(i=0;i<8;i++)
        {
            P2=table[i];
            delay(50000);
        }
    }
}
