#ifndef BSP_ADC_H
#define BSP_ADC_H

#include <stdint.h>

#define ADC_SAMPLE_COUNT 256U

void ADC_BSP_Init(void);
void ADC_StartCapture(void);
uint8_t ADC_IsDone(void);
const uint16_t *ADC_GetBuffer(void);

#endif
