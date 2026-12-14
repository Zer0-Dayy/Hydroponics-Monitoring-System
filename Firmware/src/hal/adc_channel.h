// ADC1 avoids the ADC2 conflict with Wi-Fi. Each read takes one eFuse-calibrated conversion.
// ESP32-S3 range is about 0–3100 mV at 11 dB.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#define ADC_CHANNEL_NO_PIN ((int8_t)-1)

// Treat the members as private to adc_channel.c. Initialise with ADC_CHANNEL_INIT.
typedef struct AdcChannel {
  int8_t pin_;
} AdcChannel;

#define ADC_CHANNEL_INIT {ADC_CHANNEL_NO_PIN}

// false if the pin is not an ADC1 pin (GPIO1-10 on the S3); the channel then
// stays unusable and every read fails.
bool adcChannelBegin(AdcChannel* ch, int8_t pin);
// One conversion. false on error. Reports saturation near full scale.
bool adcChannelReadMilliVolts(AdcChannel* ch, uint32_t* mv, bool* saturated);
