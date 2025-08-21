/*******************************************
 * average.c
 *
 * The averaging module associated with the runningAverage_t 
 * data type which is used for adc and accelerometer averaging.
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include "average.h"
#include <stdbool.h>
#include <stdlib.h>

struct runningAverage {
    int16_t *values;
    uint8_t index;
    uint8_t bufferSize;
    bool firstFill;
};

runningAverage_t *initRunningAverage(uint8_t size)
{
    runningAverage_t *avg = (runningAverage_t *)malloc(sizeof(runningAverage_t));
    avg->values = (int16_t *)calloc(size, sizeof(int16_t));
    avg->index = 0;
    avg->bufferSize = size;
    avg->firstFill = false;

    return avg;
}

void freeRunningAverage(runningAverage_t **avg)
{
    free((*avg)->values);
    free(*avg);
    *avg = NULL;
}

int16_t getRunningAverage(runningAverage_t *avg)
{
    int32_t sum = 0;

    uint8_t iteratorLimit = avg->firstFill ? avg->bufferSize : avg->index;
    for ( int i = 0; i < iteratorLimit; i++ ) {
        sum += avg->values[i];
    }

    if ( sum == 0 ) return 0;

    if ( avg->firstFill ) {
        return (int16_t)(sum / avg->bufferSize);
    } else {
        return (int16_t)(sum / avg->index);
    }
}

void runningAverageAdd(runningAverage_t *avg, int16_t value)
{
    avg->values[avg->index++] = value;
    if ( avg->index >= avg->bufferSize ) {
        avg->firstFill = true;
        avg->index = 0;
    }
}

uint8_t getRunningAverageBuffSize(runningAverage_t *avg)
{
    return avg->bufferSize;
}