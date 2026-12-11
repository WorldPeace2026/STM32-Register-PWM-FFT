#ifndef BSP_PWM_H
#define BSP_PWM_H

#include <stdint.h>

void PWM_Init(void);
void PWM_Tick(void);
uint8_t PWM_GetDutyIndex(void);
uint8_t PWM_GetDutyPercent_x10(void);

#endif
