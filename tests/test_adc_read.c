#include "unity.h"
#include "ADC_read.h"
#include "adc_hal.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/adc_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "average_mock.h"

#define FAKE_ADC_VALUE 0xFACCEADC // No K's in hex
#define AVG_BUFF_ADDRESS 0x24C // Address of average buffer 
#define AVERAGE_VALUE 100 // Value input into buffer 
#define ADC_ID Id1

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

void assert_f1_called_before_f2(void* f1, void* f2)
{
    int8_t i_f1 = -1;
    int8_t i_f2 = -1;

    for (uint8_t i = 0; i < FFF_CALL_HISTORY_LEN; i++)
    {
        if(fff.call_history[i] == NULL)
            break;

        if (i_f1 == -1 && fff.call_history[i] == f1) i_f1 = i;
        if (i_f2 == -1 && fff.call_history[i] == f2) i_f2 = i;        
    }
    
    TEST_ASSERT(i_f1 < i_f2);
}

void given_adc_initialised_with_average_ptr(runningAverage_t* ptr)
{
    initRunningAverage_fake.return_val = ptr;
    initADC();
    reset_fff();
}

void* get_ADCIntHandler_Function_pointer()
{
    initADC();
    void(*adcInt)(void) = ADCIntRegister_fake.arg2_val;
    reset_fff();
    return adcInt; // This returns the addresss of the ADCIntHandler 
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

/* Custom fakes */
int32_t ADCSequenceDataGet_fake_adc_value(uint32_t arg0, uint32_t arg1,
                                  uint32_t *arg2)
{
    (void)arg0;
    (void)arg1;
    *arg2 = FAKE_ADC_VALUE;
    return 0;
}


/* Unity setup and teardown */
void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    
}

/* Test cases - initADC */
void test_adc_init_enables_adc(void)
{
    // Act
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);
    
    // Assert
    TEST_ASSERT_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.periph, SysCtlPeripheralEnable_fake.arg0_val);
}

void test_adc_init_initialises_adc_sequence(void)
{
    // Act
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base, ADCSequenceConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADC_TRIGGER_PROCESSOR, ADCSequenceConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL(0, ADCSequenceConfigure_fake.arg3_val);
}

void test_adc_init_initialises_adc_sequence_step(void)
{
    // Act
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceStepConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base, ADCSequenceStepConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceStepConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(0, ADCSequenceStepConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL((ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END), ADCSequenceStepConfigure_fake.arg3_val);
}

void test_adc_init_enables_adc_sequence(void)
{
    // Act
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);
    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceEnable_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base, ADCSequenceEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceEnable_fake.arg1_val);  
}

void test_adc_init_registers_adc_interrupt(void)
{   
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_Function_pointer();
    // Act
    
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntRegister_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base, ADCIntRegister_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntRegister_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADCIntHandler, ADCIntRegister_fake.arg2_val);
}

void test_adc_init_enables_adc_before_other_adc_operations(void)
{
    // Act
    initADC();

    // Assert
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceStepConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceEnable);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntRegister);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntEnable);
}

void test_adc_init_enables_adc_interrupt(void)
{
    // Act
    initADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntEnable_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base, ADCIntEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntEnable_fake.arg1_val);  
}

void test_adc_init_initialises_average(void)
{   
    // Act
    initADC();

    // Assert
    // TODO: assert that the average initialisation function is called once
    // TODO: assert that the first argument passed is the correct buffer size
    TEST_ASSERT_EQUAL(1,initRunningAverage_fake.call_count);
    TEST_ASSERT_EQUAL(10,initRunningAverage_fake.arg0_val);

}

/* Test cases - pollADC */
void test_adc_poll_triggers_adc(void)
{
    // Act
    pollADC();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);

    // Assert
    TEST_ASSERT_EQUAL(1,ADCProcessorTrigger_fake.call_count);
    TEST_ASSERT_EQUAL(adcConfig.base ,ADCProcessorTrigger_fake.arg0_val);
    TEST_ASSERT_EQUAL(3,ADCProcessorTrigger_fake.arg1_val);
}


/* Test cases - ADCIntHandler */
void test_adc_int_handler_calls_int_clear()
{
    // Act
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_Function_pointer();
    ADCIntHandler();
    
    // Assert
    TEST_ASSERT_EQUAL(1,ADCIntClear_fake.call_count);
}

void test_adc_isr_reads_correct_channel()
{
    //Act
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_Function_pointer();
    ADCIntHandler();
    adc_config_t adcConfig;
    select_adc_based_on_id(ADC_ID, &adcConfig);

    //Assert
    TEST_ASSERT_EQUAL(adcConfig.base, ADCSequenceDataGet_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceDataGet_fake.arg1_val);
}

void test_adc_isr_write_correct_value_to_buffer(void)
{
    //Arrange
    void (*ADCIntHandler)(void)  = get_ADCIntHandler_Function_pointer();
    ADCSequenceDataGet_fake.custom_fake=ADCSequenceDataGet_fake_adc_value;

    //Act

    ADCIntHandler();
    
    //Assert
    TEST_ASSERT_EQUAL(FAKE_ADC_VALUE, *ADCSequenceDataGet_fake.arg2_val);
}

void test_adc_isr_writes_adc_value_to_correct_average_object(void) 
{
    //Arrange
    void (*ADCIntHandler)(void) = get_ADCIntHandler_Function_pointer();
    runningAverage_t* Avg = (runningAverage_t*)AVG_BUFF_ADDRESS;
    given_adc_initialised_with_average_ptr(Avg);

    //Act
    
    ADCIntHandler();

    //Assert
    TEST_ASSERT_EQUAL(AVG_BUFF_ADDRESS, runningAverageAdd_fake.arg0_val);

}


/* Test cases - readADC */

void test_given_vals_pushed_to_ADC_buffer_object_read_from_correct(void)
{
    // Arrange
    runningAverage_t* Avg = (runningAverage_t*)AVG_BUFF_ADDRESS;
    given_adc_initialised_with_average_ptr(Avg);
    // Act 

    uint32_t value = readADC();
    // Assert

    TEST_ASSERT_EQUAL(AVG_BUFF_ADDRESS, getRunningAverage_fake.arg0_val);
}

void test_given_vals_pushed_to_ADC_buffer_vals_read_correct(void)
{
    // Arrange
    getRunningAverage_fake.return_val = AVERAGE_VALUE;
    
    // Act
    
    // Assert 
    TEST_ASSERT_EQUAL(AVERAGE_VALUE, readADC());
}