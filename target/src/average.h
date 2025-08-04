#ifndef AVERAGE_H
#define AVERAGE_H

// *******************************************************
// average.h
//
// Running average functions to filter for accelerometer 
// and potentiometer ADC readings. The average is determined
// during each dynamically created instance.  
// ENCE464-FitnessMonitor
//
// Author: Shenal Herath
//
// *******************************************************

#include <stdint.h>

// Struct definition defined privately in .c file
typedef struct runningAverage runningAverage_t;

// Initialise running average structure 
runningAverage_t* initRunningAverage(uint8_t size);

// Free the memory allocated for the running average
void freeRunningAverage(runningAverage_t** avg);

// Add a new value to the running average buffer
void runningAverageAdd(runningAverage_t* avg, int16_t value);

// Get the current running average value
int16_t getRunningAverage(runningAverage_t* avg);

// Return the buffer capacity
uint8_t getRunningAverageBuffSize(runningAverage_t* avg);

#endif