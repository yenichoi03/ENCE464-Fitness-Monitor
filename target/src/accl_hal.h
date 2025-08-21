#ifndef ACCL_HAL_H
#define ACCL_HAL_H

 /*******************************************
 * accl_hal.h
 *
 * accelerometer hardware abstraction interface. Provides
 * an interface for different hardware implementations for the 
 * accelerometer.
 *  
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdint.h>

/**
 * @brief Initialise the accelerometer chip
 */
void acclHalInit(void);

/**
 * @brief Reads the accelerometer data and stores it in given array
 */
void acclHalRead(int16_t *acceleration);


#endif  // ACCL_HAL_H