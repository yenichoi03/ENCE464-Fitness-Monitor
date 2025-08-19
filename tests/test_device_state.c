#include "unity.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "display.h"

#include "freertos_mocks/freertos_mock.h"

// #include "device_state_mock.h"
#include "device_state.h"

void reset_fff(void)
{
    FFF_FREERTOS_FAKES_LIST(RESET_FAKE);
    // FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);s
    FFF_RESET_HISTORY();
}

void assert_f1_called_before_f2(void* f1, void* f2)
{
    int8_t i_f1 = -1;
    int8_t i_f2 = -1;

    for ( uint8_t i = 0; i < FFF_CALL_HISTORY_LEN; i++ ) {
        if ( fff.call_history[i] == NULL )
            break;

        if ( i_f1 == -1 && fff.call_history[i] == f1 ) i_f1 = i;
        if ( i_f2 == -1 && fff.call_history[i] == f2 ) i_f2 = i;
    }

    TEST_ASSERT(i_f1 < i_f2);
}

void setUp(void)
{
    reset_fff();
    initDeviceState();
}

void tearDown(void)
{
}

/* Test that mutexes have been called correctly */
void test_device_state_mutexes(void)
{
    // Arange

    // Act
    updateDisplayMode(DISPLAY_NUM_STATES);
    updateCurrentGoal(1000);
    updateNewGoal(1000);
    updateDebugMode(false);
    updateDisplayUnits(UNITS_SI);
    updateWorkoutStartTick(5000);
    updateFlashTicksLeft(1000);
    updateFlashMessage(0, 'e');
    updateStepsTaken(500);

    // Assert
    TEST_ASSERT_EQUAL(9, xSemaphoreTake_fake.call_count);
    TEST_ASSERT_EQUAL(9, xSemaphoreGive_fake.call_count);
}

void test_mutex_call_order(void)
{
    // Arange

    // Act and Assert
    updateDisplayMode(DISPLAY_NUM_STATES);
    updateCurrentGoal(1000);
    updateNewGoal(1000);
    updateDebugMode(false);
    updateDisplayUnits(UNITS_SI);
    updateWorkoutStartTick(5000);
    updateFlashTicksLeft(1000);
    updateFlashMessage(0, 'e');
    updateStepsTaken(500);

    assert_f1_called_before_f2((void*)xSemaphoreTake, (void*)xSemaphoreGive);
}

void test_device_state_initialised(void)
{
    // Arrange

    // Act

    // Assert
    TEST_ASSERT_EQUAL(DISPLAY_STEPS, returnDisplayMode());
    TEST_ASSERT_EQUAL(0, returnStepsTaken());
    TEST_ASSERT(returnCurrentgoal() >= 0);
    TEST_ASSERT_EQUAL(false, returnDebugMode());
    TEST_ASSERT_EQUAL(UNITS_SI, returnDisplayUnits());
    TEST_ASSERT_EQUAL(0, returnWorkoutStartTick());
    TEST_ASSERT_EQUAL(0, returnFlashTicksLeft());
    TEST_ASSERT_NOT_NULL(returnFlashMessage());
}