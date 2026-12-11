#ifndef BSP_USART_H
#define BSP_USART_H

#include <stdint.h>

void USART_Init(void);
void USART_SendString(const char *s);
void VOFA_SendSpectrum(float *mag, int count);

#endif
