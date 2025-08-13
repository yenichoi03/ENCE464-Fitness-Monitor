#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

// *******************************************************
// display_manager.h
//
// Interface for controlling the device's screen display, 
// given its current state. 
// Provides initialisation and update functions that should
// be called during system startup and at a fixed refresh rate.
// ENCE464-FitnessMonitor
//
// Author: Matthew Suter
//
// *******************************************************

#include "device_state.h"
#include "step_counter_main.h"
#include <stdint.h>

#define DISPLAY_WIDTH 16

typedef enum {
    ALIGN_LEFT = 0,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;

typedef struct {
    uint32_t stepsTaken;
    uint32_t currentGoal;
    uint32_t newGoal;
    uint16_t secondsElapsed;
    displayMode_t displayMode;
} stepsInfo_t;

// Initialises the OLED display 
void initDisplay(void); 

// Update the display, given the device's state and the length of the current workout
void displayUpdate(uint16_t secondsElapsed); 

#endif /* DISPLAY_MANAGER_H_ */
