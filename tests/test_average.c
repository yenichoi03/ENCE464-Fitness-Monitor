#include "average.h"
#include "unity.h"

#define DEFAULT_RUNNING_AVG_BUFF_SIZE 10

runningAverage_t* avg1;

void setUp(void)
{
    avg1 = initRunningAverage(DEFAULT_RUNNING_AVG_BUFF_SIZE);
}

void tearDown(void)
{
}

void test_new_average_returns_zero(void)
{
    TEST_ASSERT_EQUAL(0, getRunningAverage(avg1));
}

void test_running_average_with_one_item_pushed_returns_that_number(void)
{
    runningAverageAdd(avg1, 42);

    TEST_ASSERT_EQUAL(42, getRunningAverage(avg1));
}

void test_running_average_with_several_items_pushed_returns_correct_average()
{
    runningAverageAdd(avg1, 1);
    runningAverageAdd(avg1, 3);
    runningAverageAdd(avg1, 5);
    runningAverageAdd(avg1, 7);

    TEST_ASSERT_EQUAL(4, getRunningAverage(avg1));
}

void test_running_average_when_full_when_item_pushed_replaces_oldest_value()
{
    for ( int i = 0; i < DEFAULT_RUNNING_AVG_BUFF_SIZE; i++ ) {
        runningAverageAdd(avg1, i);
    }

    TEST_ASSERT_EQUAL(4, getRunningAverage(avg1));

    runningAverageAdd(avg1, 10);

    TEST_ASSERT_EQUAL(5, getRunningAverage(avg1));
}

void test_given_zero_and_non_zero_values_pushed_returns_correct_average(void)
{
    // Arrange
    runningAverageAdd(avg1, 1);
    runningAverageAdd(avg1, 0);
    runningAverageAdd(avg1, 5);
    runningAverageAdd(avg1, 0);
    runningAverageAdd(avg1, 12);
    runningAverageAdd(avg1, 0);  // should average to 3

    // Act

    int16_t average = getRunningAverage(avg1);

    // Assert
    TEST_ASSERT_EQUAL(3, average);
}

void test_given_two_buffer_instances_must_return_correct_independent_buffer_sizes(void)
{
    // Arrange
    uint8_t bufferSize1 = 8;
    uint8_t bufferSize2 = 7;

    runningAverage_t* runningAvg1 = initRunningAverage(bufferSize1);
    runningAverage_t* runningAvg2 = initRunningAverage(bufferSize2);

    // Act


    // Assert
    TEST_ASSERT_EQUAL(bufferSize1, getRunningAverageBuffSize(runningAvg1));
    TEST_ASSERT_EQUAL(bufferSize2, getRunningAverageBuffSize(runningAvg2));
}

void test_given_running_average_once_freed_becomes_null(void)
{
    runningAverage_t* avg2 = initRunningAverage(DEFAULT_RUNNING_AVG_BUFF_SIZE);

    runningAverageAdd(avg2, 42);
    freeRunningAverage(&avg2);

    TEST_ASSERT_EQUAL(NULL, avg2);
}
