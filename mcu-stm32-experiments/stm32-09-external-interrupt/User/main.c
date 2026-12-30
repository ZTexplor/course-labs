#include "stm32f10x.h"
#include "exti_key.h"
#include "led.h"
#include "smg.h"
#include "Delay.h"
#define speed 100
//0 1 2 3 4 5 6 7 8 9 A b C d E F
u8 smgduan[17]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,
0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e};
/*u8 smgduan[17]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,
0x7D,0x07,0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71};*/
unsigned int student_id[10]={0,0,0,0,0,0,0,0,0,0};


u8 EXTI3_Flag = 0;
u8 EXTI4_Flag = 0;

int main(void)
{
	

  u8 smg_i = 0;

  LED_Init();
  SMG_Init();
  Exti_Key_Init();

  GPIO_Write(GPIOB, (u16)smgduan[student_id[smg_i]] << 8);

  while (1)
  {
		if (EXTI3_Flag == 1)
		{
		Delay_ms(15);
		if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 0)
			{
				smg_i = (smg_i + 1) % 10;
				GPIO_Write(GPIOB, (u16)smgduan[student_id[smg_i]] << 8);

				while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 0)
					{
						Delay_ms(10);
				}
			}
			EXTI3_Flag = 0;
		}

		if (EXTI4_Flag == 1)
			{
				Delay_ms(15);
				if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) == 0)
					{
						smg_i = (smg_i + 2) % 10;
						GPIO_Write(GPIOB, (u16)smgduan[student_id[smg_i]] << 8);

						while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) == 0)
							{
								Delay_ms(10);
							}
						}
						EXTI4_Flag = 0;
					}
				}
}

