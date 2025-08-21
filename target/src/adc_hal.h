#ifndef ADC_HAL_H
#define ADC_HAL_H

/*******************************************
 * adc_hal.h
 *
 * The interface for different hardware implementations
 * for the adc functionality. Allows for portability to 
 * different microcontroller ADC architectures.
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

// ID 0 is associated with ADC0 and ID 1 is associated with ADC1 in the Tiva Hardware 

typedef enum {
    Id0,
    Id1
} id_t;

/** 
 * @brief The callback function to perform the ADC Interrupt Service Routine
 */
typedef void (*adc_complete_callback_t)(uint32_t );

/**
 * @brief Registers the hardware abstraction implementation for the adc function. 
 * 
 * @param adcID an identifier for what adc implementation to use. This can change for different boards
 * @param callback points the callback in adc_hal_....c to the adc processing function. 
 */
void adc_hal_register(id_t adcID, adc_complete_callback_t callback);

/**
 *  @brief Begins the ADC processor conversion
 * 
 *  @param adcID An identifier for what adc hardware implementation to use.
 */
void adc_hal_start_conversion(id_t adcID);


#endif /*ADC_HAL_H*/