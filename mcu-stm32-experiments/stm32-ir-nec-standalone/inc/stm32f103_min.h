/*
 * Minimal STM32F103 register definitions for the NEC IR receiver demo.
 * Only the peripherals used by this project are declared.
 */
#ifndef STM32F103_MIN_H
#define STM32F103_MIN_H

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

/* ---------------- Memory map ---------------- */
#define PERIPH_BASE      0x40000000UL
#define APB1PERIPH_BASE  (PERIPH_BASE)
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE   (PERIPH_BASE + 0x00020000UL)

#define TIM2_BASE        (APB1PERIPH_BASE + 0x00000000UL)
#define USART1_BASE      (APB2PERIPH_BASE + 0x00003800UL)
#define GPIOA_BASE       (APB2PERIPH_BASE + 0x00000800UL)
#define GPIOB_BASE       (APB2PERIPH_BASE + 0x00000C00UL)
#define AFIO_BASE        (APB2PERIPH_BASE + 0x00000000UL)
#define EXTI_BASE        (APB2PERIPH_BASE + 0x00000400UL)
#define RCC_BASE         (AHBPERIPH_BASE + 0x00001000UL)
#define FLASH_R_BASE     (AHBPERIPH_BASE + 0x00002000UL)

#define SYSTICK_BASE     0xE000E010UL
#define NVIC_BASE        0xE000E100UL

/* ---------------- RCC ---------------- */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

#define RCC ((RCC_TypeDef *)RCC_BASE)

#define RCC_CR_HSEON        (1UL << 16)
#define RCC_CR_HSERDY       (1UL << 17)
#define RCC_CR_PLLON        (1UL << 24)
#define RCC_CR_PLLRDY       (1UL << 25)

#define RCC_CFGR_SW         (3UL << 0)
#define RCC_CFGR_SW_PLL     (2UL << 0)
#define RCC_CFGR_SWS        (3UL << 2)
#define RCC_CFGR_SWS_PLL    (2UL << 2)
#define RCC_CFGR_HPRE       (0xFUL << 4)
#define RCC_CFGR_PPRE1      (7UL << 8)
#define RCC_CFGR_PPRE1_DIV2 (4UL << 8)
#define RCC_CFGR_PPRE2      (7UL << 11)
#define RCC_CFGR_PLLSRC     (1UL << 16)
#define RCC_CFGR_PLLMULL    (0xFUL << 18)
#define RCC_CFGR_PLLMULL9   (7UL << 18)

#define RCC_APB2ENR_AFIOEN  (1UL << 0)
#define RCC_APB2ENR_IOPAEN  (1UL << 2)
#define RCC_APB2ENR_IOPBEN  (1UL << 3)
#define RCC_APB2ENR_USART1EN (1UL << 14)
#define RCC_APB1ENR_TIM2EN  (1UL << 0)

/* ---------------- FLASH ---------------- */
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t RESERVED;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef;

#define FLASH ((FLASH_TypeDef *)FLASH_R_BASE)
#define FLASH_ACR_PRFTBE    (1UL << 4)
#define FLASH_ACR_LATENCY_2 (2UL << 0)

/* ---------------- GPIO ---------------- */
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

#define GPIOA ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB ((GPIO_TypeDef *)GPIOB_BASE)

/* ---------------- AFIO / EXTI ---------------- */
typedef struct {
    volatile uint32_t EVCR;
    volatile uint32_t MAPR;
    volatile uint32_t EXTICR[4];
    volatile uint32_t RESERVED;
    volatile uint32_t MAPR2;
} AFIO_TypeDef;

#define AFIO ((AFIO_TypeDef *)AFIO_BASE)

typedef struct {
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_TypeDef;

#define EXTI ((EXTI_TypeDef *)EXTI_BASE)

/* ---------------- USART ---------------- */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

#define USART1 ((USART_TypeDef *)USART1_BASE)
#define USART_SR_TXE   (1UL << 7)
#define USART_SR_TC    (1UL << 6)
#define USART_CR1_UE   (1UL << 13)
#define USART_CR1_TE   (1UL << 3)
#define USART_CR1_RE   (1UL << 2)

/* ---------------- TIM2 ---------------- */
typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
} TIM_TypeDef;

#define TIM2 ((TIM_TypeDef *)TIM2_BASE)

/* ---------------- SysTick / NVIC ---------------- */
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

#define SysTick ((SysTick_TypeDef *)SYSTICK_BASE)
#define SYSTICK_CTRL_ENABLE    (1UL << 0)
#define SYSTICK_CTRL_TICKINT   (1UL << 1)
#define SYSTICK_CTRL_CLKSOURCE (1UL << 2)

#define NVIC_ISER0 REG32(NVIC_BASE + 0x000)
#define NVIC_IPR(n) (*(volatile uint8_t *)(0xE000E400UL + (n)))

/* ---------------- Small helpers ---------------- */
static inline void irq_disable(void) { __asm volatile ("cpsid i" ::: "memory"); }
static inline void irq_enable(void)  { __asm volatile ("cpsie i" ::: "memory"); }

#endif /* STM32F103_MIN_H */
