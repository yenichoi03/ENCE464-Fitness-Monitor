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

#define ACCL_BUFF_SIZE 10

typedef struct{
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

// Initialises and configures the pins on accelerometer chip and the mean accelerometer values to ACCL_BUFF_SIZE
void initAccl(void);       

// Return the current acceleration vector
vector3_t getAccl(void);   

#endif /* ACCL_MANAGER_H_ */
