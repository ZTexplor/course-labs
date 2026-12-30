/*
 * STM32F103 + HS0038 infrared receiver demo (NEC protocol)
 *
 * Hardware assumed by this project (the usual STM32F103 minimum board):
 *   PA8  - HS0038 OUT (IR receiver, active low, needs pull-up)
 *   PB0  - LED1 (toggled on every valid new key)
 *   PA9  - USART1_TX  -> USB-TTL RX
 *   PA10 - USART1_RX  (not used)
 *   HSE  - 8 MHz crystal, SYSCLK = 72 MHz (falls back to HSI 8 MHz)
 *
 * USART1: 9600 8N1. On every valid NEC frame the sketch prints:
 *   000
 * followed by the decoded 32-bit code, address and command.
 */
#include "stm32f103_min.h"

#define UART_BAUD 9600UL

uint32_t SystemCoreClock = 8000000UL;

volatile uint32_t g_ms;

volatile uint32_t g_ir_code;
volatile uint8_t  g_ir_ready;

static volatile uint16_t s_last_edge;
static volatile uint8_t  s_bitcnt;
static volatile uint8_t  s_receiving;
static volatile uint32_t s_code;

/* ------------------------------------------------------------------ */
/* Clock                                                              */
/* ------------------------------------------------------------------ */
static void clock_init(void)
{
    uint32_t timeout = 0x50000UL;

    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY) && --timeout) {
    }

    if (RCC->CR & RCC_CR_HSERDY) {
        /* 8 MHz HSE x 9 = 72 MHz, APB1 = 36 MHz, APB2 = 72 MHz */
        FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

        RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2 |
                       RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL);
        RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9 | RCC_CFGR_PPRE1_DIV2;

        RCC->CR |= RCC_CR_PLLON;
        while (!(RCC->CR & RCC_CR_PLLRDY)) {
        }

        RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
        while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
        }

        SystemCoreClock = 72000000UL;
    } else {
        /* No crystal: keep the 8 MHz internal oscillator. USART and the
         * 1 us time base are both derived from SystemCoreClock, so they
         * stay correct, only the CPU is slower. */
        SystemCoreClock = 8000000UL;
    }
}

/* ------------------------------------------------------------------ */
/* SysTick 1 ms                                                       */
/* ------------------------------------------------------------------ */
static void systick_init(void)
{
    SysTick->LOAD = (SystemCoreClock / 1000UL) - 1UL;
    SysTick->VAL  = 0;
    SysTick->CTRL = SYSTICK_CTRL_CLKSOURCE |
                    SYSTICK_CTRL_TICKINT |
                    SYSTICK_CTRL_ENABLE;
}

void SysTick_Handler(void)
{
    g_ms++;
}

static void delay_ms(uint32_t ms)
{
    uint32_t start = g_ms;
    while ((g_ms - start) < ms) {
        __asm volatile ("wfi");
    }
}

/* ------------------------------------------------------------------ */
/* GPIO                                                               */
/* ------------------------------------------------------------------ */
static void gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN |
                    RCC_APB2ENR_IOPAEN |
                    RCC_APB2ENR_IOPBEN;

    /* PA8: input with pull-up (HS0038 idles high)
     * PA9: alternate-function push-pull, 50 MHz (USART1_TX)
     * PA10: floating input (USART1_RX) */
    GPIOA->CRH = (GPIOA->CRH & ~0x00000FFFUL) | 0x000004B8UL;
    GPIOA->ODR |= (1UL << 8);          /* pull-up on PA8 */

    /* PB0: output push-pull, 2 MHz (LED1) */
    GPIOB->CRL = (GPIOB->CRL & ~0x0000000FUL) | 0x00000002UL;
    GPIOB->BSRR = (1UL << 0);          /* LED off for an active-low LED */
}

/* ------------------------------------------------------------------ */
/* USART1                                                             */
/* ------------------------------------------------------------------ */
static void uart_init(uint32_t baud)
{
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    USART1->BRR = (SystemCoreClock + (baud / 2UL)) / baud;
    USART1->CR2 = 0;
    USART1->CR3 = 0;
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

static void uart_putc(char c)
{
    while (!(USART1->SR & USART_SR_TXE)) {
    }
    USART1->DR = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}

static char hex_digit(uint8_t v)
{
    return (v < 10) ? (char)('0' + v) : (char)('A' + v - 10);
}

static void uart_put_hex8(uint8_t v)
{
    uart_putc(hex_digit((uint8_t)(v >> 4)));
    uart_putc(hex_digit((uint8_t)(v & 0x0F)));
}

static void uart_put_hex32(uint32_t v)
{
    uart_put_hex8((uint8_t)(v >> 24));
    uart_put_hex8((uint8_t)(v >> 16));
    uart_put_hex8((uint8_t)(v >> 8));
    uart_put_hex8((uint8_t)v);
}

static void ir_report(uint32_t code)
{
    uint8_t addr = (uint8_t)(code & 0xFF);
    uint8_t cmd  = (uint8_t)((code >> 16) & 0xFF);

    uart_puts("\r\n000\r\nIR=0x");
    uart_put_hex32(code);
    uart_puts(" A=");
    uart_put_hex8(addr);
    uart_puts(" C=");
    uart_put_hex8(cmd);
    uart_puts("\r\n");
}

/* ------------------------------------------------------------------ */
/* TIM2: free-running 1 us time base for pulse measurement            */
/* ------------------------------------------------------------------ */
static void timer2_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    TIM2->PSC = (SystemCoreClock / 1000000UL) - 1UL;  /* 1 tick = 1 us */
    TIM2->ARR = 0xFFFFUL;
    TIM2->EGR = 1UL;                                  /* load PSC now */
    TIM2->CNT = 0;
    TIM2->CR1 = 1UL;                                  /* CEN */
    s_last_edge = (uint16_t)TIM2->CNT;
}

/* ------------------------------------------------------------------ */
/* EXTI8 on PA8, falling edge                                         */
/* ------------------------------------------------------------------ */
static void exti_init(void)
{
    /* EXTI8 -> port A (EXTICR[2], lowest nibble) */
    AFIO->EXTICR[2] = (AFIO->EXTICR[2] & ~0x0000000FUL) | 0x00000000UL;

    EXTI->IMR  |= (1UL << 8);
    EXTI->FTSR |= (1UL << 8);
    EXTI->RTSR &= ~(1UL << 8);
    EXTI->PR    = (1UL << 8);

    NVIC_IPR(23) = 0x40;          /* EXTI9_5_IRQn */
    NVIC_ISER0   = (1UL << 23);
}

/*
 * NEC frame, as seen on the HS0038 output (inverted):
 *   leader : 9 ms low + 4.5 ms high, next falling edge 13.5 ms later
 *   bit 0  : 560 us low + 560 us high,  next falling edge 1.125 ms later
 *   bit 1  : 560 us low + 1.69 ms high, next falling edge 2.25 ms later
 *   repeat : 9 ms low + 2.25 ms high,   next falling edge 11.25 ms later
 *
 * Measuring the time between falling edges is therefore enough and is
 * less sensitive to interrupt latency than measuring the high time.
 */
void EXTI9_5_IRQHandler(void)
{
    if (!(EXTI->PR & (1UL << 8))) {
        return;
    }
    EXTI->PR = (1UL << 8);

    uint16_t now = (uint16_t)TIM2->CNT;
    uint16_t dt  = (uint16_t)(now - s_last_edge);
    s_last_edge = now;

    if (dt < 300U) {                       /* contact bounce / noise */
        return;
    }

    if (dt >= 10000U && dt <= 20000U) {    /* leader or repeat */
        if (dt >= 12500U) {                /* 13.5 ms: new frame */
            s_bitcnt = 0;
            s_code = 0;
            s_receiving = 1;
        } else {                           /* 11.25 ms: repeat code */
            s_receiving = 0;
        }
        return;
    }

    if (!s_receiving) {
        return;
    }

    if (dt >= 800U && dt <= 1500U) {
        /* bit 0: nothing to add */
    } else if (dt >= 1800U && dt <= 2800U) {
        s_code |= (1UL << s_bitcnt);       /* NEC sends LSB first */
    } else {
        s_receiving = 0;
        return;
    }

    s_bitcnt++;

    if (s_bitcnt >= 32U) {
        s_receiving = 0;

        uint8_t addr  = (uint8_t)(s_code & 0xFF);
        uint8_t naddr = (uint8_t)((s_code >> 8) & 0xFF);
        uint8_t cmd   = (uint8_t)((s_code >> 16) & 0xFF);
        uint8_t ncmd  = (uint8_t)((s_code >> 24) & 0xFF);

        /* address + /address and command + /command must match */
        if (((addr ^ naddr) == 0xFFU) && ((cmd ^ ncmd) == 0xFFU)) {
            g_ir_code = s_code;
            g_ir_ready = 1;
        }
    }
}

static int ir_take(uint32_t *code)
{
    if (!g_ir_ready) {
        return 0;
    }

    irq_disable();
    *code = g_ir_code;
    g_ir_ready = 0;
    irq_enable();
    return 1;
}

/* ------------------------------------------------------------------ */
int main(void)
{
    clock_init();
    systick_init();
    gpio_init();
    uart_init(UART_BAUD);
    timer2_init();
    exti_init();
    irq_enable();

    uart_puts("\r\nSTM32F103 NEC IR\r\n");
    uart_puts("UART1 9600 8N1\r\n");
    uart_puts("000\r\n");
    uart_puts("Press a key...\r\n");

    uint32_t code;

    for (;;) {
        if (ir_take(&code)) {
            GPIOB->ODR ^= (1UL << 0);      /* LED1 toggles on new key */
            ir_report(code);
        }
        delay_ms(10);
    }
}
