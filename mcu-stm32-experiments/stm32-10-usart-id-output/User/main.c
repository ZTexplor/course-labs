#include "stm32f10x.h"
#include "led.h"
#include <stdio.h>
#include "USART_Init_Config.h"
#include "usart.h"
#include "Delay.h"

#define speed 100
unsigned int student_id[10]={0,0,0,0,0,0,0,0,0,0};
int main(void){
		char temp[4] = {'0','0','0',' '};
		int i =0;
//  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//  USART1_Init(9600);
		USART_Init_Config();

		while(1){
			USART_ClearFlag(USART1,USART_FLAG_TC);
			for(i=0;i<4;i++){
			USART_SendData(USART1,temp[i]);
			Delay_ms(500);
			}
	}
}

