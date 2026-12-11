#include "bsp_usart.h"
#include "system.h"
#include "stm32f103_regs.h"

static void usart_putc(char c)
{
    while (!(USART1->SR & USART_SR_TXE)) { }
    USART1->DR = (uint32_t)(uint8_t)c;
}

static void usart_send_int(int v)
{
    char buf[12];
    int i = 0;
    int neg = 0;

    if (v < 0) {
        neg = 1;
        v = -v;
    }
    if (v == 0) {
        usart_putc('0');
        return;
    }
    while (v > 0 && i < (int)sizeof(buf)) {
        buf[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    if (neg) usart_putc('-');
    while (i > 0) {
        usart_putc(buf[--i]);
    }
}

static void usart_send_float(float v)
{
    int whole;
    int frac;
    int neg = 0;

    if (v < 0.0f) {
        neg = 1;
        v = -v;
    }
    whole = (int)v;
    frac = (int)((v - (float)whole) * 10000.0f + 0.5f);
    if (neg) usart_putc('-');
    usart_send_int(whole);
    usart_putc('.');
    if (frac < 1000) usart_putc('0');
    if (frac < 100) usart_putc('0');
    if (frac < 10) usart_putc('0');
    usart_send_int(frac);
}

void USART_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;

    GPIOA->CRH &= ~(0xFFUL << 4);
    GPIOA->CRH |= (0xBUL << 4);
    GPIOA->CRH &= ~(0xFUL << 8);
    GPIOA->CRH |= (0x4UL << 8);

    USART1->BRR = (uint16_t)(SystemCoreClock / 115200UL);
    USART1->CR1 |= USART_CR1_TE | USART_CR1_UE;
}

void USART_SendString(const char *s)
{
    while (*s) {
        usart_putc(*s++);
    }
}

void VOFA_SendSpectrum(float *mag, int count)
{
    int i;

    USART_SendString("fft:");
    for (i = 0; i < count; i++) {
        if (i > 0) usart_putc(',');
        usart_send_float(mag[i]);
    }
    usart_putc('\n');
}
