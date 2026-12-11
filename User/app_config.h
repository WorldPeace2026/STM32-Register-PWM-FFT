#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

#define PWM_FREQ_HZ           18U
#define DUTY_SWITCH_MS        3000U
#define DUTY_STEP_COUNT       7U
#define ADC_SAMPLE_COUNT      256U
#define FFT_DISPLAY_BINS      128U
#define ADC_SAMPLE_RATE_HZ    5120U
#define USART_BAUDRATE        115200U
#define SYSTEM_CLOCK_HZ       72000000U
#define TIM2_CLK_HZ           72000000U
#define TIM2_PSC              7199U
#define TIM2_ARR              ((TIM2_CLK_HZ / (TIM2_PSC + 1U) / PWM_FREQ_HZ) - 1U)

#endif
