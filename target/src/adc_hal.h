#ifndef ADC_HAL_H
#define ADC_HAL_H

// ID zero is associated with the Tiva Hardware 
#define ADC_ID 0

/** 
 * The callback function to perform the ADC Interrupt Service Routine
 */
typedef void (*adc_complete_callback_t)(uint32_t );

/**
 * @brief Registers the hardware abstraction implementation for the adc function. 
 * 
 * @param id an identifier for what adc implementation to use. This can change for different boards
 * @param callback points the callback in adc_hal_....c to the adc processing function. 
 */
void adc_hal_register(uint8_t id, adc_complete_callback_t callback);

/**
 *  @brief Begins the ADC processor conversion
 * 
 *  @param id An identifier for what adc hardware implementation to use.
 */
void adc_hal_start_conversion(uint8_t id);


#endif /*ADC_HAL_H*/