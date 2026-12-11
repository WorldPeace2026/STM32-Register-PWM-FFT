#ifndef BSP_IC_H
#define BSP_IC_H

#include <stdint.h>

extern volatile float g_freq_hz;
extern volatile float g_duty_percent;

void IC_Init(void);
void IC_Update(void);
float IC_GetFreq(void);
float IC_GetDuty(void);

#endif
