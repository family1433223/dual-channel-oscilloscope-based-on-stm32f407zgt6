#include "adc.h"

void ADC_SplitDualChannelSamples(const uint16_t *src, uint16_t *ch1, uint16_t *ch2, uint16_t samples_per_channel)
{
    uint16_t i;

    for (i = 0; i < samples_per_channel; ++i) {
        ch1[i] = src[i * 2U];
        ch2[i] = src[i * 2U + 1U];
    }
}

float ADC_ConvertToVoltage(uint16_t adc_value)
{
    float adc_voltage;

    adc_voltage = ((float)adc_value * ADC_REFERENCE_VOLTAGE) / ADC_FULL_SCALE;
    return adc_voltage * (ADC_MAX_INPUT_VOLTAGE / ADC_REFERENCE_VOLTAGE);
}
