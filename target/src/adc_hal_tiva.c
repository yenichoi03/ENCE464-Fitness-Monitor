/*******************************************
 * adc_hal_tiva.c
 *
 * Hardward implementation for the ADC functionality associated 
 * with the tiva board.
 *  
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/sysctl.h"
#include "adc_hal.h"

typedef void (*adc_int_handler_t)(void);

typedef struct {
    uint32_t base;
    uint32_t periph;
    adc_int_handler_t intHandler;
} adc_config_t;

static adc_complete_callback_t adcUserCallback = NULL;
static adc_config_t adcConfig;

static void ADC0IntHandler(void)
{
    uint32_t value;
    ADCSequenceDataGet(ADC0_BASE, 3, &value);
    ADCIntClear(ADC0_BASE, 3);

    if (adcUserCallback) {
        adcUserCallback(value);
    }
}

static void ADC1IntHandler(void)
{
    uint32_t value;
    ADCSequenceDataGet(ADC1_BASE, 3, &value);
    ADCIntClear(ADC1_BASE, 3);

    if (adcUserCallback) {
        adcUserCallback(value);
    }
}

adc_config_t* ADCSelect(id_t adcID, adc_config_t *adcConfig)
{
    switch (adcID) {
        case 0:
            adcConfig->base = ADC0_BASE;
            adcConfig->periph = SYSCTL_PERIPH_ADC0;
            adcConfig->intHandler = ADC0IntHandler;
            break;
        case 1:
            adcConfig->base = ADC1_BASE;
            adcConfig->periph = SYSCTL_PERIPH_ADC1;
            adcConfig->intHandler = ADC1IntHandler;
            break;
        default:
            printf("Invalid id for ADC registration");
            adcConfig->base = 0;
            adcConfig->periph = 0;
            adcConfig->intHandler = NULL;
            break;
    }

    return adcConfig;
}

void adc_hal_register(id_t adcID, adc_complete_callback_t callback)
{

    ADCSelect(adcID, &adcConfig);

    SysCtlPeripheralEnable(adcConfig.periph);

        // Wait for the peripheral to finish enabling before doing anything else
    while(!SysCtlPeripheralReady(adcConfig.periph)) {
        continue;
    }
        // Enable sample sequence 3 with a processor signal trigger.  Sequence 3
        // will do a single sample when the processor sends a signal to start the
        // conversion.
    ADCSequenceConfigure(adcConfig.base, 3, ADC_TRIGGER_PROCESSOR, 0);

        //
    // Configure step 0 on sequence 3.  Sample channel 0 (ADC_CTL_CH0) in
    // single-ended mode (default) and configure the interrupt flag
    // (ADC_CTL_IE) to be set when the sample is done.  Tell the ADC logic
    // that this is the last conversion on sequence 3 (ADC_CTL_END).  Sequence
    // 3 has only one programmable step.  Sequence 1 and 2 have 4 steps, and
    // sequence 0 has 8 programmable steps.  Since we are only doing a single
    // conversion using sequence 3 we will only configure step 0.  For more
    // on the ADC sequences and steps, refer to the LM3S1968 datasheet.
    ADCSequenceStepConfigure(adcConfig.base, 3, 0, ADC_CTL_CH0 | ADC_CTL_IE |
    ADC_CTL_END);

    // Since sample sequence 3 is now configured, it must be enabled.
    ADCSequenceEnable(adcConfig.base, 3);

    //
    // Register the interrupt handler
    ADCIntRegister(adcConfig.base, 3, adcConfig.intHandler);

    //
    // Enable interrupts for ADC0 sequence 3 (clears any outstanding interrupts)
    ADCIntEnable(adcConfig.base, 3);

    adcUserCallback = callback;
}

void adc_hal_start_conversion(id_t adcID) 
{
    ADCSelect(adcID, &adcConfig);
    ADCProcessorTrigger(adcConfig.base, 3);
}