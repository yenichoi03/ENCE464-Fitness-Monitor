/*
 * accl_manager.h
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *
 *  FitnessThur9-1
 */

#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

#include "average.h"

#include <stdint.h> // needed to init the vector type

#define ACCL_BUFF_SIZE 10

typedef struct{
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

void acclInit(void);        // set up library
vector3_t acclGet(void);   // Return acceleration vector


#endif /* ACCL_MANAGER_H_ */
