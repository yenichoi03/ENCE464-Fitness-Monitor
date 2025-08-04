#ifndef BUTTON_MANAGER_H_
#define BUTTON_MANAGER_H_

// *******************************************************
// button_manager.h
//
// Provides initialisation and periodic update functions
// that modify the device state based on user interaction.
// ENCE464-FitnessMonitor
//
// Author: Group20
//
// *******************************************************

#include "step_counter_main.h"

// Init buttons and switch I/O handlers
void initBtn(void);

// Run at a fixed rate, modifies the device state according to the user's button and switch inputs
void btnUpdateState(deviceStateInfo_t* deviceStateInfo);

#endif /* BUTTON_MANAGER_H_ */
