#include "bsp_ic.h"
#include "system.h"
#include "stm32f103_regs.h"

volatile float g_freq_hz;
volatile float g_duty_percent;

#define TIM3_CLK_HZ   72000000UL

static uint32_t ic_read_ccr(volatile uint32_t *ccr)
{
    return *ccr;
}

void IC_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    GPIOA->CRL &= ~(0xFFUL << 24);
    GPIOA->CRL |= (0x44UL << 24);

    TIM3->PSC = 0;
    TIM3->ARR = 0xFFFF;
    TIM3->CCMR1 &= ~0xFFFFUL;
    TIM3->CCMR1 |= (1UL << 0) | (2UL << 8);
    TIM3->CCER |= (1UL << 0) | (1UL << 4);
    TIM3->DIER |= (1UL << 1) | (1UL << 2);
    TIM3->CR1 |= (1UL << 0);

    g_freq_hz = 0.0f;
    g_duty_percent = 0.0f;
}

void IC_Update(void)
{
    static uint32_t rise1, rise2, fall_between;
    static uint8_t have_rise;
    uint32_t cap;
    uint32_t period;
    uint32_t high;

    if (TIM3->SR & (1UL << 1)) {
        TIM3->SR &= ~(1UL << 1);
        cap = ic_read_ccr(&TIM3->CCR1);
        if (have_rise) {
            rise2 = cap;
            period = (rise2 >= rise1) ? (rise2 - rise1) : (0x10000UL - rise1 + rise2);
            if (period > 0U) {
                g_freq_hz = (float)TIM3_CLK_HZ / (float)period;
            }
        }
        rise1 = cap;
        have_rise = 1U;
    }

    if (TIM3->SR & (1UL << 2)) {
        TIM3->SR &= ~(1UL << 2);
        fall_between = ic_read_ccr(&TIM3->CCR2);
        if (have_rise) {
            high = (fall_between >= rise1) ? (fall_between - rise1) : (0x10000UL - rise1 + fall_between);
            period = (uint32_t)((g_freq_hz > 0.1f) ? (TIM3_CLK_HZ / g_freq_hz) : 0U);
            if (period > 0U) {
                g_duty_percent = 100.0f * (float)high / (float)period;
            }
        }
    }
}

float IC_GetFreq(void)
{
    return g_freq_hz;
}

float IC_GetDuty(void)
{
    return g_duty_percent;
}
