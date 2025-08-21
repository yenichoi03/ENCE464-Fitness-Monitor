#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

// *******************************************************
// accl_read.h
//
// Manages accelerometer (x, y,z) data collection.
// ENCE464-FitnessMonitor
//
// Author: Matt Suter, group 20
//
// *******************************************************

#include <stdint.h> 
#include "average.h"

#define ACCL_BUFF_SIZE 3

/**
 * @brief Initialises accelerometer and the mean 
 * accelerometer values to ACCL_BUFF_SIZE
 */
void initAccl(void);

/**
 * @brief Returns an array of 3 int16_t values representing
 * the x, y, and z acceleration data
 */
void getAcclData(int16_t* acceleration);

#endif /* ACCL_MANAGER_H_ */
