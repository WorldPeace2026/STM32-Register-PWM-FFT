#include "fft.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static float s_re[FFT_SIZE];
static float s_im[FFT_SIZE];

static void bit_reverse(float *re, float *im, int n)
{
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i < j) {
            float tr = re[i]; re[i] = re[j]; re[j] = tr;
            float ti = im[i]; im[i] = im[j]; im[j] = ti;
        }
        int m = n >> 1;
        while (m >= 1 && j >= m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }
}

void FFT_Compute256(const uint16_t *adc, float *mag_out)
{
    int n = FFT_SIZE;

    for (int i = 0; i < n; i++) {
        s_re[i] = ((float)adc[i] - 2048.0f) / 2048.0f;
        s_im[i] = 0.0f;
    }

    bit_reverse(s_re, s_im, n);

    for (int len = 2; len <= n; len <<= 1) {
        float ang = -2.0f * (float)M_PI / (float)len;
        float wlen_re = cosf(ang);
        float wlen_im = sinf(ang);
        for (int i = 0; i < n; i += len) {
            float w_re = 1.0f;
            float w_im = 0.0f;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = i + j;
                int v = i + j + half;
                float t_re = w_re * s_re[v] - w_im * s_im[v];
                float t_im = w_re * s_im[v] + w_im * s_re[v];
                s_re[v] = s_re[u] - t_re;
                s_im[v] = s_im[u] - t_im;
                s_re[u] += t_re;
                s_im[u] += t_im;
                float nw_re = w_re * wlen_re - w_im * wlen_im;
                float nw_im = w_re * wlen_im + w_im * wlen_re;
                w_re = nw_re;
                w_im = nw_im;
            }
        }
    }

    for (int k = 0; k < FFT_MAG_BINS; k++) {
        mag_out[k] = sqrtf(s_re[k] * s_re[k] + s_im[k] * s_im[k]);
    }
}
