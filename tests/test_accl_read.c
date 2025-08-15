#include "unity.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "average_mock.h"
#include "tiva_mocks/accl_hal_mock.h"

#include "accl_read.h"

int16_t acclValues[3] = {0, 0, 0};
int16_t FAKE_ACCL_READING[3] = {-100, 200, 300};

void reset_fff(void)
{
    FFF_AVERAGE_FAKES_LIST(RESET_FAKE);
    FFF_ACCL_HAL_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setUp(void)
{
    reset_fff();
    acclValues[0] = 0;
    acclValues[1] = 0;
    acclValues[2] = 0;
}

void tearDown(void)
{
}

void test_accl_init_calls_correct_functions(void)
{
    // Arrange
    // Act
    initAccl();

    // Assert
    TEST_ASSERT_EQUAL(1, acclHalInit_fake.call_count);
    TEST_ASSERT_EQUAL(3, initRunningAverage_fake.call_count);
}

void test_get_accl_data_calls_correct_functions(void)
{
    // Arrange
    // Act
    getAcclData(acclValues);

    // Assert
    TEST_ASSERT_EQUAL(1, acclHalRead_fake.call_count);
    TEST_ASSERT_EQUAL(3, runningAverageAdd_fake.call_count);
    TEST_ASSERT_EQUAL(3, getRunningAverage_fake.call_count);
}

void test_get_accl_data_returns_correct_values(void)
{
    // Arrange
    SET_RETURN_SEQ(getRunningAverage, FAKE_ACCL_READING, 3)
    // Act
    getAcclData(acclValues);

    // Assert
    TEST_ASSERT_EQUAL(FAKE_ACCL_READING[0], acclValues[0]);
    TEST_ASSERT_EQUAL(FAKE_ACCL_READING[1], acclValues[1]);
    TEST_ASSERT_EQUAL(FAKE_ACCL_READING[2], acclValues[2]);
}