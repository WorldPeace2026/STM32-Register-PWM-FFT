#ifndef STM32F103_REGS_H
#define STM32F103_REGS_H

#include <stdint.h>

#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       PERIPH_BASE
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE        (PERIPH_BASE + 0x00020000UL)

#define RCC_BASE              (AHBPERIPH_BASE + 0x1000UL)
#define FLASH_R_BASE          (AHBPERIPH_BASE + 0x2000UL)
#define GPIOA_BASE            (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE            (APB2PERIPH_BASE + 0x0C00UL)
#define AFIO_BASE             (APB2PERIPH_BASE + 0x0000UL)
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE             (APB1PERIPH_BASE + 0x0400UL)
#define TIM4_BASE             (APB1PERIPH_BASE + 0x0800UL)
#define USART1_BASE           (APB2PERIPH_BASE + 0x3800UL)
#define ADC1_BASE             (APB2PERIPH_BASE + 0x2400UL)
#define ADC2_BASE             (APB2PERIPH_BASE + 0x2800UL)
#define DMA1_BASE             (AHBPERIPH_BASE + 0x0000UL)
#define PWR_BASE              (APB1PERIPH_BASE + 0x7000UL)

#define RCC                   ((RCC_TypeDef *)RCC_BASE)
#define FLASH                 ((FLASH_TypeDef *)FLASH_R_BASE)
#define GPIOA                 ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                 ((GPIO_TypeDef *)GPIOB_BASE)
#define AFIO                  ((AFIO_TypeDef *)AFIO_BASE)
#define TIM2                  ((TIM_TypeDef *)TIM2_BASE)
#define TIM3                  ((TIM_TypeDef *)TIM3_BASE)
#define TIM4                  ((TIM_TypeDef *)TIM4_BASE)
#define USART1                ((USART_TypeDef *)USART1_BASE)
#define ADC1                  ((ADC_TypeDef *)ADC1_BASE)
#define DMA1                  ((DMA_TypeDef *)DMA1_BASE)
#define PWR                   ((PWR_TypeDef *)PWR_BASE)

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

typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t EVCR;
    volatile uint32_t MAPR;
    volatile uint32_t EXTICR[4];
    volatile uint32_t RESERVED;
    volatile uint32_t MAPR2;
} AFIO_TypeDef;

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
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_TypeDef;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMPR1;
    volatile uint32_t SMPR2;
    volatile uint32_t JOFR1;
    volatile uint32_t JOFR2;
    volatile uint32_t JOFR3;
    volatile uint32_t JOFR4;
    volatile uint32_t HTR;
    volatile uint32_t LTR;
    volatile uint32_t SQR1;
    volatile uint32_t SQR2;
    volatile uint32_t SQR3;
    volatile uint32_t JDR1;
    volatile uint32_t JDR2;
    volatile uint32_t JDR3;
    volatile uint32_t JDR4;
    volatile uint32_t JDR5;
    volatile uint32_t DR;
    volatile uint32_t CR3;
} ADC_TypeDef;

typedef struct {
    volatile uint32_t CCR;
    volatile uint32_t CNDTR;
    volatile uint32_t CPAR;
    volatile uint32_t CMAR;
} DMA_Channel_TypeDef;

typedef struct {
    volatile uint32_t ISR;
    volatile uint32_t IFCR;
} DMA_TypeDef;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CSR;
} PWR_TypeDef;

#define DMA1_Channel1         ((DMA_Channel_TypeDef *)(DMA1_BASE + 0x0008UL))

#define RCC_CR_HSION          (1UL << 0)
#define RCC_CR_HSIRDY         (1UL << 1)
#define RCC_CR_HSEON          (1UL << 16)
#define RCC_CR_HSERDY         (1UL << 17)
#define RCC_CR_PLLON          (1UL << 24)
#define RCC_CR_PLLRDY         (1UL << 25)
#define RCC_CFGR_SW_PLL       (2UL << 0)
#define RCC_CFGR_SWS_PLL      (2UL << 2)
#define RCC_CFGR_PLLSRC_HSE   (1UL << 16)
#define RCC_CFGR_PLLMULL9     (7UL << 18)
#define RCC_CFGR_HPRE_DIV1    (0UL << 4)
#define RCC_CFGR_PPRE1_DIV2   (4UL << 8)
#define RCC_CFGR_PPRE2_DIV1   (0UL << 11)

#define RCC_APB2ENR_IOPAEN    (1UL << 2)
#define RCC_APB2ENR_USART1EN  (1UL << 14)
#define RCC_APB2ENR_ADC1EN    (1UL << 9)
#define RCC_APB2ENR_AFIOEN    (1UL << 0)
#define RCC_APB1ENR_TIM2EN    (1UL << 0)
#define RCC_APB1ENR_TIM3EN    (1UL << 1)
#define RCC_APB1ENR_TIM4EN    (1UL << 2)
#define RCC_AHBENR_DMA1EN     (1UL << 0)

#define FLASH_ACR_LATENCY_2   (2UL << 0)
#define FLASH_ACR_PRFTBE      (1UL << 4)

#define PWR_CR_DBP            (1UL << 8)

#define ADC_CR2_ADON          (1UL << 0)
#define ADC_CR2_CAL           (1UL << 2)
#define ADC_CR2_EXTTRIG       (1UL << 20)
#define ADC_CR2_EXTTRIG_SWSTART (1UL << 22)
#define ADC_CR2_ALIGN         (1UL << 11)
#define ADC_CR2_DMA           (1UL << 8)
#define ADC_CR2_CONT          (1UL << 1)

#define ADC_SR_EOC            (1UL << 1)

#define USART_SR_TXE          (1UL << 7)
#define USART_CR1_UE            (1UL << 13)
#define USART_CR1_TE            (1UL << 3)

#define NVIC_ISER0            (*(volatile uint32_t *)0xE000E100UL)
#define NVIC_ICER0            (*(volatile uint32_t *)0xE000E180UL)

#define SCB_VTOR              (*(volatile uint32_t *)0xE000ED08UL)

#define SysTick_CTRL          (*(volatile uint32_t *)0xE000E010UL)
#define SysTick_LOAD          (*(volatile uint32_t *)0xE000E014UL)
#define SysTick_VAL           (*(volatile uint32_t *)0xE000E018UL)

#define SysTick_CTRL_ENABLE   (1UL << 0)
#define SysTick_CTRL_TICKINT  (1UL << 1)
#define SysTick_CTRL_CLKSOURCE (1UL << 2)

#endif
