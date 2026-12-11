#ifndef FFT_H
#define FFT_H

#include <stdint.h>

#define FFT_SIZE 256
#define FFT_MAG_BINS 128

void FFT_Compute256(const uint16_t *adc, float *mag_out);

#endif
