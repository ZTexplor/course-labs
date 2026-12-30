#include "stm32f10x.h"
#include "SysTick.h"
#include "led.h"
#include "hwjs.h"

#define STUDENT_ID "0000000000"

int main()
{
  u8  i = 0;
  u32 Data1 = 0;
  u16 k;
  u8  v;
  char c;
  const char *p;
  GPIO_InitTypeDef  GPIO_InitStructure;
  USART_InitTypeDef USART_InitStructure;

  SysTick_Init(72);
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
  LED_Init();
  Hwjs_Init();

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

  GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
  GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  USART_InitStructure.USART_BaudRate      = 9600;
  USART_InitStructure.USART_WordLength      = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits      = USART_StopBits_1;
  USART_InitStructure.USART_Parity        = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode        = USART_Mode_Tx | USART_Mode_Rx;
  USART_Init(USART1, &USART_InitStructure);
  USART_Cmd(USART1, ENABLE);

  p = "ID:" STUDENT_ID "\r\n";
  while (*p) {
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    USART_SendData(USART1, (u8)(*p++));
  }

  while (1) {
    if (hw_jsbz == 1) {
      hw_jsbz = 0;
      if (Data1 != hw_jsm) {
        GPIO_WriteBit(GPIOB, GPIO_Pin_0,
          (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_0)));

        p = "ID:" STUDENT_ID " KEY:";
        while (*p) {
          while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
          USART_SendData(USART1, (u8)(*p++));
        }

        for (k = 0; k < 8; k++) {
          v = (u8)((hw_jsm >> (28 - k * 4)) & 0x0F);
          c = (v < 10) ? (u8)('0' + v) : (u8)('A' + v - 10);
          while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
          USART_SendData(USART1, (u8)c);
        }

        p = "\r\n";
        while (*p) {
          while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
          USART_SendData(USART1, (u8)(*p++));
        }
      }
      Data1 = hw_jsm;
      hw_jsm = 0;
    }
    i++;
    if (i % 20 == 0) {
      led1 = !led1;
    }
    delay_ms(10);
  }
}
