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
#include "adc_hal.h"
//*****************************************************************************
// Constants
//*****************************************************************************
#define AVERAGE_BUFFER_SIZE 10
//*****************************************************************************
// Static variables
//*****************************************************************************
static uint32_t adcValue;
static runningAverage_t* ADCAverage;


void pollADC(void)
{
    // Initiate a conversion
    //
    adc_hal_start_conversion(ADC_ID);
}

//*****************************************************************************
//
// The handler for the ADC conversion complete interrupt.
//
//*****************************************************************************
static void adcValueCallback(uint32_t value)
{
    adcValue = value;
    runningAverageAdd(ADCAverage, adcValue);
}


//*****************************************************************************
// Initialisation functions for the ADC
//*****************************************************************************

void initADC (void)
{
    // Initialise the running average buffer for the ADC
    ADCAverage = initRunningAverage(AVERAGE_BUFFER_SIZE);
    adc_hal_register(ADC_ID, adcValueCallback);
}

uint32_t readADC() {
      return getRunningAverage(ADCAverage);
}

