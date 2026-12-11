#ifndef DELAY_H
#define DELAY_H

#include <stdint.h>

void Delay_Init(void);
void Delay_ms(uint32_t ms);
uint32_t Delay_GetTick(void);

#endif
