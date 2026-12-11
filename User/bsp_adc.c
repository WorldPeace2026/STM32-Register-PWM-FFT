#include "bsp_adc.h"
#include "stm32f103_regs.h"

static uint16_t s_adc_buf[ADC_SAMPLE_COUNT];
static volatile uint8_t s_done;

static void tim4_adc_trigger_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    TIM4->PSC = 27;
    TIM4->ARR = 499;
    TIM4->CCR4 = 100;
    TIM4->CCMR2 &= ~(0xFFUL << 8);
    TIM4->CCMR2 |= (6UL << 12) | (1UL << 11);
    TIM4->CCER |= (1UL << 12);
    TIM4->CR2 &= ~(7UL << 4);
    TIM4->CR2 |= (5UL << 4);
}

void ADC_BSP_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_ADC1EN;
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    GPIOA->CRL &= ~(0xFUL << 4);
    GPIOA->CRL |= (0UL << 4);

    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
        PWR->CR |= PWR_CR_DBP;
    RCC->CFGR &= ~(3UL << 14);
    RCC->CFGR |= (2UL << 14);

    tim4_adc_trigger_init();

    DMA1_Channel1->CPAR = (uint32_t)&ADC1->DR;
    DMA1_Channel1->CMAR = (uint32_t)s_adc_buf;
    DMA1_Channel1->CNDTR = ADC_SAMPLE_COUNT;
    DMA1_Channel1->CCR = (7UL << 8) | (1UL << 4) | (1UL << 0);

    ADC1->CR2 |= ADC_CR2_ADON;
    {
        volatile int i;
        for (i = 0; i < 10000; i++) { }
    }
    ADC1->CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL) { }

    ADC1->CR2 |= ADC_CR2_DMA | ADC_CR2_EXTTRIG;
    ADC1->CR2 &= ~(7UL << 17);
    ADC1->CR2 |= (4UL << 17);
    ADC1->CR2 &= ~ADC_CR2_CONT;

    ADC1->SMPR2 &= ~(7UL << 3);
    ADC1->SMPR2 |= (7UL << 3);
    ADC1->SQR1 &= ~(0xFUL << 20);
    ADC1->SQR3 = 1UL;

    s_done = 1U;
}

void ADC_StartCapture(void)
{
    s_done = 0U;
    DMA1->IFCR = (0xFUL << 4);
    DMA1_Channel1->CNDTR = ADC_SAMPLE_COUNT;
    DMA1_Channel1->CCR |= (1UL << 0);

    TIM4->CNT = 0;
    TIM4->SR &= ~(1UL << 0);
    TIM4->CR1 |= (1UL << 0);

    ADC1->CR2 |= ADC_CR2_EXTTRIG_SWSTART;
}

uint8_t ADC_IsDone(void)
{
    if (!s_done && (DMA1->ISR & (1UL << 1))) {
        DMA1_Channel1->CCR &= ~(1UL << 0);
        TIM4->CR1 &= ~(1UL << 0);
        DMA1->IFCR = (1UL << 1);
        s_done = 1U;
    }
    return s_done;
}

const uint16_t *ADC_GetBuffer(void)
{
    return s_adc_buf;
}



