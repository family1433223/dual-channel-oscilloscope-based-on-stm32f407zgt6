#ifndef __ADC_H
#define __ADC_H

#include "main.h"

void ADC_SplitDualChannelSamples(const uint16_t *src, uint16_t *ch1, uint16_t *ch2, uint16_t samples_per_channel);
float ADC_ConvertToVoltage(uint16_t adc_value);

#endif
