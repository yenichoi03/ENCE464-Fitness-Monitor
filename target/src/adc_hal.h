#ifndef ADC_HAL_H
#define ADC_HAL_H

#include <stdint.h>

#define ADC_ID 0

typedef void (*adc_complete_callback_t)(uint32_t );

void adc_hal_register(uint8_t id, adc_complete_callback_t callback);

void adc_hal_start_conversion(uint8_t id);


#endif /*ADC_HAL_H*/