/* *******************************************************
 * switches.h
 *
 * Interface for reading and debouncing a digital switch input.
 * Provides initialisation, periodic update, and a helper
 * function to abstract switch reads for other modules.
 * ENCE464-FitnessMonitor
 *
 * Author: Daniel Rabbidge
 *
 * ********************************************************/

#ifndef SWITCHES_H_
#define SWITCHES_H_

#include <stdbool.h>
#include <stdint.h>

// enum SWNames {UP = 0, DOWN, LEFT, RIGHT, NUM_BUTS};
enum SWStates { SW_UP = 0,
                SW_DOWN,
                SW_NO_CHANGE };

// Debounce algorithm: A state machine is associated with the switch.
// A state change occurs only after NUM_SW_POLLS consecutive polls have
// read the pin in the opposite condition, before the state changes and
// a flag is set.  Set NUM_SW_POLLS according to the polling rate.

// *******************************************************

/**
 * @brief Initialise the variables associated with the switch defined by the constants above.
 */
void initSwitch(void);

/**
 * @brief Function designed to be called regularly. It polls the switch and updates variables associated with the switch if necessary.
 */
void updateSwitch(void);

/**
 * @brief Function that returns the state of the switch. Used to abstract GPIO function calls in other modules
 */
bool isSwitchUp(void);

#endif /*SWITCHES_H_*/
