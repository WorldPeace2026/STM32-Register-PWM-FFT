#include "delay.h"
#include "system.h"
#include "stm32f103_regs.h"

static volatile uint32_t s_tick_ms;

void SysTick_Handler(void)
{
    s_tick_ms++;
}

void Delay_Init(void)
{
    s_tick_ms = 0;
    SysTick_LOAD = (SystemCoreClock / 1000UL) - 1UL;
    SysTick_VAL = 0;
    SysTick_CTRL = SysTick_CTRL_CLKSOURCE | SysTick_CTRL_TICKINT | SysTick_CTRL_ENABLE;
}

void Delay_ms(uint32_t ms)
{
    uint32_t start = s_tick_ms;
    while ((s_tick_ms - start) < ms) { }
}

uint32_t Delay_GetTick(void)
{
    return s_tick_ms;
}
