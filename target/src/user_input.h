#ifndef USER_INPUT_H_
#define USER_INPUT_H_

// *******************************************************
// user_input.h
//
// Provides initialisation and periodic update functions
// that modify the device state based on user interaction.
// ENCE464-FitnessMonitor
//
// Author: Group20
//
// *******************************************************

/**
 * @brief Init input buttons and switch I/O handlers
 */
void initInput(void);

/**
 * @brief Modifies the device state according to the user's button and switch inputs
 */
void inputUpdateState(void);

#endif /* USER_INPUT_H_ */
