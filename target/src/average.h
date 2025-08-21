#ifndef AVERAGE_H
#define AVERAGE_H

/*******************************************
 * average.h
 *
 * Running average functions to filter for accelerometer 
 * and potentiometer ADC readings. The average is determined
 * during each dynamically created instance.  
 * ENCE464-FitnessMonitor
 * 
 * Author: Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdint.h>

// Struct definition defined privately in .c file
typedef struct runningAverage runningAverage_t;

/**
 * @brief Initialise running average structure
 */
runningAverage_t* initRunningAverage(uint8_t size);

/**
 * @brief Free the memory allocated for the running average
 */
void freeRunningAverage(runningAverage_t** avg);

/**
 * @brief Add a new value to the running average buffer
 */
void runningAverageAdd(runningAverage_t* avg, int16_t value);

/**
 * @brief Get the current running average value
 */
int16_t getRunningAverage(runningAverage_t* avg);

/**
 * @brief Return the buffer capacity
 */
uint8_t getRunningAverageBuffSize(runningAverage_t* avg);

#endif