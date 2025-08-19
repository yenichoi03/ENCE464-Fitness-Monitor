#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

// *******************************************************
// accl_manager.h
//
// Manages accelerometer (x, y,z) data collection.
// ENCE464-FitnessMonitor
//
// Author: Matt Suter
//
// *******************************************************

#include <stdint.h> 
#include "average.h"

#define ACCL_BUFF_SIZE 3

// typedef struct {
//        int16_t x;
//        int16_t y;
//        int16_t z;
// } accl_t;


/**
 * Initialises accelerometer and the mean
 * accelerometer values to ACCL_BUFF_SIZE
 */
void initAccl(void);

/**
 * Returns an array of 3 int16_t values representing
 * the x, y, and z acceleration data
 */
void getAcclData(int16_t* acceleration);

#endif /* ACCL_MANAGER_H_ */
