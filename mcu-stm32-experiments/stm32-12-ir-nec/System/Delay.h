#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

/* 基于 SysTick 的精确延时（不依赖课程模板的 SysTick.h） */
void delay_us(u32 nus);
void delay_ms(u32 nms);

#endif
