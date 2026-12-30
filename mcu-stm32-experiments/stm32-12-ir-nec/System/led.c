#include "led.h"

u8 led1 = 1;

void LED_Init(void)
{
  GPIO_InitTypeDef g;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

  g.GPIO_Pin   = GPIO_Pin_0;
  g.GPIO_Mode  = GPIO_Mode_Out_PP;
  g.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &g);

  GPIO_SetBits(GPIOB, GPIO_Pin_0);
}
