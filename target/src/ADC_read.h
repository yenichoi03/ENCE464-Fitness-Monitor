#ifndef ADC_READ_H_
#define ADC_READ_H_

// *******************************************************
// ADC_read.h
//
// Interface for configuring and reading from the ADC.
// Responsible for periodic sampling and interrupt handler.
//
// Author: Group20
//
// *******************************************************

#include <stdint.h>

// ADC interrupt handler 
// void ADCIntHandler(void);

// Initialise the ADC hardware and interrupt setup 
void initADC (void);

// Called periodically at high frequency to initiate a conversion
void pollADC(void);         

// Call to read the stored ADC reading
uint32_t readADC(void);     

#endif //ADC_READ_H_
