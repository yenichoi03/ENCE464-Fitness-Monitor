#ifndef ACCL_HAL_H
#define ACCL_HAL_H

#include <stdint.h>

/**
 * Initialise the accelerometer chip
 */
void acclHalInit(void);

/**
 * Reads the accelerometer data
 * and stores it in given array
 */
void acclHalRead(int16_t *acceleration);

/**
 *
 */

#endif  // ACCL_HAL_H