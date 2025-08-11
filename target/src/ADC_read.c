//*****************************************************************************
//
// ADC_read.c - interrupt-driven ADC interface that samples with AIN0
//
// Adapted from ADCdemo1.c by P.J. Bones (UCECE)
//
//*****************************************************************************
// Based on the 'convert' series from 2016
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/sysctl.h"
#include "average.h"
//*****************************************************************************
// Constants
//*****************************************************************************
#define AVERAGE_BUFFER_SIZE 10
//*****************************************************************************
// Static variables
//*****************************************************************************
static uint32_t adcValue;
static runningAverage_t* ADCAverage;

//*****************************************************************************
//
// The interrupt handler for the for SysTick interrupt.
//
//*****************************************************************************
void pollADC(void)
{
    // Initiate a conversion
    //
    ADCProcessorTrigger(ADC0_BASE, 3);
}

//*****************************************************************************
//
// The handler for the ADC conversion complete interrupt.
//
//*****************************************************************************
static void ADCIntHandler(void)
{
	// Get the single sample from ADC0.  ADC_BASE is defined in
	// inc/hw_memmap.h
	ADCSequenceDataGet(ADC0_BASE, 3, &adcValue);
	//
	// Clean up, clearing the interrupt
	ADCIntClear(ADC0_BASE, 3);

    runningAverageAdd(ADCAverage, adcValue);
}

//*****************************************************************************
// Initialisation functions for the ADC
//*****************************************************************************

void initADC (void)
{
    // Initialise the running average buffer for the ADC
    ADCAverage = initRunningAverage(AVERAGE_BUFFER_SIZE);
    
}

uint32_t readADC() {
      return getRunningAverage(ADCAverage);
}

