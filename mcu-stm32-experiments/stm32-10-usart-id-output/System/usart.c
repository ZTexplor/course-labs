#include "usart.h"

/*
 * 任务一：USART1 初始化 + 中断接收回显
 */
void USART1_Init(u32 bound)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef  NVIC_InitStructure;

    /* 第 1 步：开时钟。USART1 在 APB2 上，所以用 APB2PeriphClockCmd */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    /* 第 2 步：配 GPIO。TX 交给外设驱动 -> 复用推挽；RX 只做输入 -> 浮空输入 */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;          /* PA9  = TX */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;     /* 复用推挽输出 */
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;          /* PA10 = RX */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; /* 浮空输入（教材原注释误写为"模拟输入"）*/
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    /* 说明：RX 也可配 GPIO_Mode_IPU（上拉输入），RM0008 同样认可，详见 README */

    /* 第 3 步：配串口参数 */
    USART_InitStructure.USART_BaudRate            = bound;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;   /* 8 位数据 */
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;      /* 1 个停止位 */
    USART_InitStructure.USART_Parity              = USART_Parity_No;       /* 无奇偶校验 */
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    /* 第 4 步：使能串口 + 清发送完成标志 + 开接收中断 */
    USART_Cmd(USART1, ENABLE);
    USART_ClearFlag(USART1, USART_FLAG_TC);
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);   /* RXNE：接收数据寄存器非空 */

    /* 第 5 步：NVIC。只要用中断，这一步不能省，否则中断进不来 */
    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/* 发送 1 字节：先等 TXE（发送寄存器空），再写 DR，最后等 TC（真正发完） */
void USART1_SendByte(u8 data)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, data);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}

/* 发送字符串 */
void USART1_SendString(const char *s)
{
    while (*s != '\0')
    {
        USART1_SendByte((u8)*s);
        s++;
    }
}

/* 串口 1 中断服务函数：函数名由启动文件规定，不能改 */
void USART1_IRQHandler(void)
{
    u8 r, d;

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        r = USART_ReceiveData(USART1);   /* 读 DR，硬件自动清 RXNE，无需再 ClearFlag */
        d = r++;                           /* 原样回显：发 Hello World 回 Hello World */
        /* d = r + 1;  // 教材写法，本意为"回显并加一"，发 A 会收到 B（见 README 差异说明）*/

        USART_SendData(USART1, d);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }
		USART_ClearFlag(USART1,USART_FLAG_TC);
}
