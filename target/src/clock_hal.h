#ifndef CLOCK_HAL_H
#define CLOCK_HAL_H

/*******************************************
 * clock_hal.h
 *
 * The interface for clock implementations for different 
 * microcontroller system clocks
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

/**
 * @brief Defines the system clock for different hardware implementations
 */
void clockHalInit(void);


#endif /*CLOCK_HAL_H*/