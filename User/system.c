#include "system.h"
#include "stm32f103_regs.h"

uint32_t SystemCoreClock = 8000000UL;

void SystemInit(void)
{
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY)) { }

    /* The Proteus template has no external crystal connected, so run from HSI. */
    RCC->CFGR &= ~3UL;
    while ((RCC->CFGR & (3UL << 2)) != 0UL) { }

    SystemCoreClock = 8000000UL;
}


