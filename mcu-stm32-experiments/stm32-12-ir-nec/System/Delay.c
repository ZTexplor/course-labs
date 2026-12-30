#include "Delay.h"

void delay_us(u32 nus)
{
	u32 temp;

	SysTick->LOAD = nus * 72;   /* 72MHz 主频 */
	SysTick->VAL  = 0x00;
	SysTick->CTRL = 0x05;       /* bit2=1 用 HCLK, bit0=1 使能, bit1=0 不产生中断 */

	do
	{
		temp = SysTick->CTRL;
	} while((temp & 0x01) && !(temp & (1 << 16)));   /* 等 COUNTFLAG 置位 */

	SysTick->CTRL = 0x00;
	SysTick->VAL  = 0x00;
}

void delay_ms(u32 nms)
{
	while(nms--)
	{
		delay_us(1000);
	}
}
