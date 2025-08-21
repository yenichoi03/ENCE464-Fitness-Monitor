#ifndef ADC_READ_H_
#define ADC_READ_H_

/*******************************************
 * ADC_read.h
 *
 * Interface for configuring and reading from the ADC.
 * Responsible for periodic sampling and interrupt handler.
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/


#include <stdint.h>

// ADC interrupt handler 
// void ADCIntHandler(void);

/**
 * @brief Initialise the ADC hardware and interrupt setup 
 */
void initADC(void);

/**
 * @brief Called periodically at high frequency to initiate a conversion
 */
void pollADC(void);         


/**
 * @brief Call to read the stored ADC reading
 */
uint32_t readADC(void);     

#endif //ADC_READ_H_
