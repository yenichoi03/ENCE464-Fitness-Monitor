/*******************************************
 * user_input_hal.h
 *
 * The abstraction layer interface for the user input module.
 * Provides the interface for different hardware implementations for
 * user inputs into the step monitor.
 *
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef USER_INPUT_HAL_
#define USER_INPUT_HAL_


#include <stdbool.h>

/**
 * @brief Initialises the user input hardware. Buttons, switches, wifi, bluetooth etc.
 */
void inputHalInit(void);

/**
 * @brief Polls the input states to check for changes to the user input. 
 */
void inputPoll(void);

/**
 * @brief Checks for a right input signal.
 */
bool inputCheckRight(void);

/**
 * @brief Checks for a left input signal.
 */
bool inputCheckLeft(void);

/**
 * @brief Checks for an up input signal.
 */
bool inputCheckUp(void);

/**
 * @brief Checks for a down input signal.
 */
bool inputCheckDown(void);

/**
 * @brief Checks for a debug signal.
 */
bool inputCheckDebug(void);

/**
 * @brief Checks for whether down signal is held down.
 */
bool inputCheckDownHeld(void);


#endif /*USER_INPUT_HAL_*/