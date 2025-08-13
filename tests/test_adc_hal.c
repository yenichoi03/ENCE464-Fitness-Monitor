#include "unity.h"
#include "adc_hal.h"
#include"ADC_read.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/adc_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "average_mock.h"

#define ADC_ID Id0

/* Helper functions */      
void reset_fff(void)
{
    FFF_ADC_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_AVERAGE_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

void* get_ADCIntHandler_function_pointer()
{
    initADC();
    void(*ADCIntHandler)(void) = ADCIntRegister_fake.arg2_val;
    reset_fff();
    return ADCIntHandler; // This returns the addresss of the ADCIntHandler 
}

typedef struct {
    uint32_t base;
    uint32_t periph;
} adc_config_t;

adc_config_t* select_adc_based_on_id(id_t adcID, adc_config_t *adcConfig)
{
    
    switch (adcID) {
        case 0:
            adcConfig->base = ADC0_BASE;
            adcConfig->periph = SYSCTL_PERIPH_ADC0;
            break;
        case 1:
            adcConfig->base = ADC1_BASE;
            adcConfig->periph = SYSCTL_PERIPH_ADC1;
            break;
        default:
            printf("Invalid id for ADC registration");
            adcConfig->base = 0;
            adcConfig->periph = 0;
            break;
    }

    return adcConfig;
}

/* Unity setup and teardown */
void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    
}

/*Test cases */

void test_initADC_enables_adc(void)
{
    // Act
    initADC();

    // Assert 
    TEST_ASSERT_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
}


void test_initADC_configures_correct_periph_from_id(void)
{
    // Act
    initADC();
    
    // Assert
    if (ADC_ID == Id0) {
        TEST_ASSERT_EQUAL(SYSCTL_PERIPH_ADC0, SysCtlPeripheralEnable_fake.arg0_val);
    } else if (ADC_ID == Id1) {
        TEST_ASSERT_EQUAL(SYSCTL_PERIPH_ADC1, SysCtlPeripheralEnable_fake.arg0_val);
    } else {
        TEST_FAIL();
        TEST_FAIL_MESSAGE("Invalid id for ADC registration.\n");
    }
}

void test_initADC_configures_correct_base_from_id(void)
{
    initADC();
    
    // Assert
    if (ADC_ID == Id0) {
        TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceConfigure_fake.arg0_val);
    } else if (ADC_ID == Id1) {
        TEST_ASSERT_EQUAL(ADC1_BASE, ADCSequenceConfigure_fake.arg0_val);
    } else {
        TEST_FAIL();
        TEST_FAIL_MESSAGE("Invalid id for ADC registration.\n");
    }
}

void test_initADC_enables_adc_interrupt(void)
{
    // Act
    initADC();

    // Assert
    TEST_ASSERT_EQUAL(3, ADCIntEnable_fake.arg1_val);   // Sample sequence sets what certain pins can be used for the interrupt
}

void test_initADC_enables_adc_sequence(void)
{
    // Act
    initADC();

    // Assert
    TEST_ASSERT_EQUAL(3, ADCSequenceEnable_fake.arg1_val);  
}

void test_initADC_configures_adc_sequence_to_trigger_source(void)
{
    // Act
    initADC();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(3, ADCSequenceConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADC_TRIGGER_PROCESSOR, ADCSequenceConfigure_fake.arg2_val);       // The trigger source that initiates the sample sequence
    TEST_ASSERT_EQUAL(0, ADCSequenceConfigure_fake.arg3_val);                           // The relative priority of the sample sequence with respect to the other sample sequences.
}

void test_initADC_configures_adc_sequence_step(void)
{
    // Act
    initADC();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceStepConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(3, ADCSequenceStepConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(0, ADCSequenceStepConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL((ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END), ADCSequenceStepConfigure_fake.arg3_val); // The configuration of this step;
}


void test_initADC_registers_correct_adc_interrupt_handler(void)
{   
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_function_pointer();
    // Act
    
    initADC();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntRegister_fake.call_count);
    TEST_ASSERT_EQUAL(3, ADCIntRegister_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADCIntHandler, ADCIntRegister_fake.arg2_val);
} 


void test_adc_isr_reads_correct_channel()
{
    //Act
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_function_pointer();
    ADCIntHandler();

    //Assert
    TEST_ASSERT_EQUAL(3, ADCSequenceDataGet_fake.arg1_val);
}

void test_adc_poll_triggers_adc(void)
{
    // Act
    pollADC();

    // Assert
    TEST_ASSERT_EQUAL(1,ADCProcessorTrigger_fake.call_count);
    TEST_ASSERT_EQUAL(3,ADCProcessorTrigger_fake.arg1_val);
}




