#ifndef AVERAGE_H
#define AVERAGE_H

#include <stdint.h>

typedef struct runningAverage runningAverage_t;

runningAverage_t* initRunningAverage(uint8_t size);
void freeRunningAverage(runningAverage_t** avg);

int16_t getRunningAverage(runningAverage_t* avg);
void runningAverageAdd(runningAverage_t* avg, int16_t value);

uint8_t getRunningAverageBuffSize(runningAverage_t* avg);

#endif