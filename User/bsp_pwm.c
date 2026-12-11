#include "bsp_pwm.h"
#include "delay.h"
#include "stm32f103_regs.h"

#define PWM_FREQ_HZ        18UL
#define PWM_STEP_MS        3000UL
#define PWM_STEP_COUNT     7U

static const uint16_t s_duty_percent_x10[PWM_STEP_COUNT] = { 125, 250, 375, 500, 625, 750, 875 };
static uint8_t s_step;
static uint32_t s_last_switch_ms;

static void pwm_apply_duty(uint8_t idx)
{
    uint32_t arr = TIM2->ARR;
    uint32_t ccr = ((uint32_t)s_duty_percent_x10[idx] * (arr + 1UL)) / 1000UL;
    TIM2->CCR1 = ccr;
}

void PWM_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    GPIOA->CRL &= ~(0xFUL << 0);
    GPIOA->CRL |= (0xBUL << 0);

    TIM2->PSC = 99;
    TIM2->ARR = 39999;
    TIM2->CCR1 = 0;
    TIM2->CCMR1 &= ~(0xFFUL << 0);
    TIM2->CCMR1 |= (6UL << 4) | (1UL << 3);
    TIM2->CCER |= (1UL << 0);
    TIM2->CR1 |= (1UL << 7);
    TIM2->EGR |= (1UL << 0);
    TIM2->CR1 |= (1UL << 0);

    s_step = 0;
    s_last_switch_ms = Delay_GetTick();
    pwm_apply_duty(s_step);
}

void PWM_Tick(void)
{
    uint32_t now = Delay_GetTick();
    if ((now - s_last_switch_ms) >= PWM_STEP_MS) {
        s_last_switch_ms = now;
        s_step = (uint8_t)((s_step + 1U) % PWM_STEP_COUNT);
        pwm_apply_duty(s_step);
    }
}

uint8_t PWM_GetDutyIndex(void)
{
    return s_step;
}

uint8_t PWM_GetDutyPercent_x10(void)
{
    return s_duty_percent_x10[s_step];
}
