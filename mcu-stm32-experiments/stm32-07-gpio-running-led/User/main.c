#include "stm32f10x.h"                  
#include "led.h"
//#include "key.h"
#include "Delay.h"
#define speed 100
unsigned char deng[]={0x0001,0x0002,0x0004,
0x0008,0x0010,0x0020,0x0040,0x0080};
int main(void)
{
  LED_Init();
	while(1){
		int i=7;
		for (i=7;i>=0;i--){
			GPIO_Write(GPIOA,~deng[i]);
			Delay_ms(speed);
		}
	}
}
