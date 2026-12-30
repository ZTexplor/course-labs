#include "hwjs.h"
#include "SysTick.h"

u32 hw_jsm;
u8  hw_jsbz;

void Hwjs_Init()
{
  GPIO_InitTypeDef GPIO_InitStructure;
  EXTI_InitTypeDef EXTI_InitStructure;
  NVIC_InitTypeDef NVIC_InitStructure;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource8);

  EXTI_ClearITPendingBit(EXTI_Line8);

  EXTI_InitStructure.EXTI_Line = EXTI_Line8;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);

  NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}

u8 HW_jssj()
{
  u8 t = 0;
  while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8) == 1)
  {
    t++;
    delay_us(20);
    if (t >= 250) return t;
  }
  return t;
}

void EXTI9_5_IRQHandler(void)
{
  u8 Tim = 0, Ok = 0, Data = 0, Num = 0;

  while (1)
  {
    if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8) == 1)
    {
      Tim = HW_jssj();
      if (Tim >= 250) break;

      if (Tim >= 200 && Tim < 250){
        Ok = 1;
      }
      else if (Tim >= 60 && Tim < 90){
        Data = 1;
      }
      else if (Tim >= 10 && Tim < 50){
        Data = 0;
      }

      if (Ok == 1){
        hw_jsm <<= 1;
        hw_jsm += Data;
        if (Num >= 32){
          hw_jsbz = 1;
          break;
        }
      }
      Num++;
    }
  }
  EXTI_ClearITPendingBit(EXTI_Line8);
}
