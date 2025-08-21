/*******************************************
 * display.c
 *
 * Handles drawing to the device's screen, given its
 * current state
 *
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

#include "device_state.h"
#include "settings.h"
#include <stdint.h>


typedef struct {
    uint32_t stepsTaken;
    uint32_t currentGoal;
    uint32_t newGoal;
    uint16_t secondsElapsed;
    displayMode_t displayMode;
} stepsInfo_t;

/**
 * @brief Initialises the display for the step monitor
 */
void initDisplay(void); 

/**
 * @brief Update the display, given the device's state and the length of the current workout
 */
void displayUpdate(uint16_t secondsElapsed); 

/**
 * @brief Overrides the display with a message
 */
void flashMessage(char* toShow);

#endif /* DISPLAY_MANAGER_H_ */
