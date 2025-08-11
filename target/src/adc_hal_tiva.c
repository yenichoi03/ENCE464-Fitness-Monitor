/**
 * Hardward implementation for the ADC functionality associated 
 * with the tiva board.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/sysctl.h"
#include "adc_hal.h"

static adc_complete_callback_t adcUserCallback = NULL;


static void ADCIntHandler(void)
{
    uint32_t value;
    ADCSequenceDataGet(ADC0_BASE, 3, &value);
    ADCIntClear(ADC0_BASE,3);

    if (adcUserCallback) {
        adcUserCallback(value);
    }
}


void adc_hal_register(uint8_t id, adc_complete_callback_t callback)
{
    if (id == 0) {
        SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

            // Wait for the peripheral to finish enabling before doing anything else
        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {
            continue;
        }
            // Enable sample sequence 3 with a processor signal trigger.  Sequence 3
            // will do a single sample when the processor sends a signal to start the
            // conversion.
        ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);

            //
        // Configure step 0 on sequence 3.  Sample channel 0 (ADC_CTL_CH0) in
        // single-ended mode (default) and configure the interrupt flag
        // (ADC_CTL_IE) to be set when the sample is done.  Tell the ADC logic
        // that this is the last conversion on sequence 3 (ADC_CTL_END).  Sequence
        // 3 has only one programmable step.  Sequence 1 and 2 have 4 steps, and
        // sequence 0 has 8 programmable steps.  Since we are only doing a single
        // conversion using sequence 3 we will only configure step 0.  For more
        // on the ADC sequences and steps, refer to the LM3S1968 datasheet.
        ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_CH0 | ADC_CTL_IE |
        ADC_CTL_END);

        // Since sample sequence 3 is now configured, it must be enabled.
        ADCSequenceEnable(ADC0_BASE, 3);

        //
        // Register the interrupt handler
        ADCIntRegister (ADC0_BASE, 3, ADCIntHandler);
    
        //
        // Enable interrupts for ADC0 sequence 3 (clears any outstanding interrupts)
        ADCIntEnable(ADC0_BASE, 3);

        adcUserCallback = callback;
    } 
}

void adc_hal_start_conversion(uint8_t id) 
{
    if (id==0) {
        ADCProcessorTrigger(ADC0_BASE, 3);
    }
}