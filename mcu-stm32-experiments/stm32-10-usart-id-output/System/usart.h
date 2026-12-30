#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include <stdio.h>

void USART1_Init(u32 bound);            // 初始化 USART1
void USART1_SendByte(u8 data);          // 发送 1 个字节（阻塞等待）
void USART1_SendString(const char *s);  // 发送字符串，用于主动发 Hello World

#endif
