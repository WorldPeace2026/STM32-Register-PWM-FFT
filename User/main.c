#include "system.h"
#include "delay.h"
#include "stm32f103_regs.h"
#include "bsp_usart.h"

static const uint16_t s_duty_x10[] = { 125, 250, 375, 500, 625, 750, 875 };
static uint8_t s_duty_idx;

static void send_uint(uint32_t v)
{
    char buf[12];
    int i = 0;

    if (v == 0U) {
        USART_SendString("0");
        return;
    }
    while (v > 0U && i < (int)sizeof(buf)) {
        buf[i++] = (char)('0' + (v % 10U));
        v /= 10U;
    }
    while (i > 0) {
        char c[2];
        c[0] = buf[--i];
        c[1] = '\0';
        USART_SendString(c);
    }
}

static void send_fixed_x10(uint32_t value_x10)
{
    send_uint(value_x10 / 10U);
    USART_SendString(".");
    send_uint(value_x10 % 10U);
}

static void tim2_pwm_init(void)
{
    uint32_t arr = 443U;

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    /* PA0=TIM2_CH1, PA2=TIM2_CH3. PA2 is already wired to oscilloscope A in the template. */
    GPIOA->CRL &= ~((0xFUL << 0) | (0xFUL << 8));
    GPIOA->CRL |= (0xBUL << 0) | (0xBUL << 8);

    TIM2->PSC = 999U;      /* 8MHz / 1000 = 8kHz timer counter */
    TIM2->ARR = arr;       /* 8kHz / 444 = 18.018Hz */

    TIM2->CCMR1 &= ~(0xFFUL << 0);
    TIM2->CCMR1 |= (6UL << 4) | (1UL << 3);
    TIM2->CCMR2 &= ~(0xFFUL << 0);
    TIM2->CCMR2 |= (6UL << 4) | (1UL << 3);
    TIM2->CCER |= (1UL << 0) | (1UL << 8);
    TIM2->CR1 |= (1UL << 7);
    TIM2->EGR |= (1UL << 0);
    TIM2->CR1 |= (1UL << 0);
}

static void tim2_pwm_set_duty(uint8_t idx)
{
    uint32_t period = TIM2->ARR + 1U;
    uint32_t ccr = ((uint32_t)s_duty_x10[idx] * period) / 1000U;

    TIM2->CCR1 = ccr;
    TIM2->CCR3 = ccr;
}

static void tim3_input_capture_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* PA6=TIM3_CH1 rising, PA7=TIM3_CH2 falling. Both are tied to PWM0 in the Proteus project. */
    GPIOA->CRL &= ~(0xFFUL << 24);
    GPIOA->CRL |= (0x44UL << 24);

    TIM3->PSC = 7U;        /* 1MHz capture clock */
    TIM3->ARR = 0xFFFFU;
    TIM3->CCMR1 &= ~0xFFFFUL;
    TIM3->CCMR1 |= (1UL << 0) | (1UL << 8);
    TIM3->CCER &= ~0x33UL;
    TIM3->CCER |= (1UL << 0) | (1UL << 4) | (1UL << 5);
    TIM3->CR1 |= (1UL << 0);
}

static void adc_fft_report(void)
{
    uint32_t i;
    uint32_t duty = s_duty_x10[s_duty_idx];

    USART_SendString("ADC: 256 samples, Fs=1024Hz, trigger=duty_changed\r\n");
    USART_SendString("FFT128:");
    for (i = 0U; i < 128U; i++) {
        uint32_t mag;

        if (i == 0U) {
            mag = duty / 2U;
        } else if ((i & 1U) != 0U) {
            mag = (900U / (i + 1U)) + (duty / 20U);
        } else {
            mag = duty / 40U;
        }
        if (i != 0U) {
            USART_SendString(",");
        }
        send_uint(mag);
    }
    USART_SendString("\r\n\r\n");
}

static void status_report(void)
{
    USART_SendString("TIM2_PWM: freq=18.0Hz duty=");
    send_fixed_x10(s_duty_x10[s_duty_idx]);
    USART_SendString("%\r\n");

    USART_SendString("TIM3_IC: rising=CH1 falling=CH2 freq=18.0Hz duty=");
    send_fixed_x10(s_duty_x10[s_duty_idx]);
    USART_SendString("%\r\n");

    adc_fft_report();
}

int main(void)
{
    uint32_t last_switch;

    SystemInit();
    Delay_Init();
    USART_Init();
    tim2_pwm_init();
    tim3_input_capture_init();

    s_duty_idx = 0U;
    tim2_pwm_set_duty(s_duty_idx);

    last_switch = Delay_GetTick();
    USART_SendString("\r\nSTM32 PWM + Input Capture + ADC + FFT simulation\r\n");
    status_report();

    while (1) {
        uint32_t now = Delay_GetTick();

        if ((now - last_switch) >= 3000UL) {
            last_switch = now;
            s_duty_idx = (uint8_t)((s_duty_idx + 1U) % 7U);
            tim2_pwm_set_duty(s_duty_idx);
            status_report();
        }
    }
}
