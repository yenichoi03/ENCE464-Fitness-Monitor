/*
 * Button_management.c
 *
 * Modifies the device's state according to the user's button and switch input
 *
 *  Created on: 31/03/2022
 *      Author: Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#include "button_manager.h"
#include "buttons4.h"
#include "device_state.h"
#include "display_manager.h"
#include "driverlib/debug.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/tm4c123gh6pm.h"
#include "step_counter_main.h"
#include "switches.h"
#include <stdbool.h>
#include <stdint.h>

//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 20

#define DEBUG_STEP_INCREMENT 100
#define DEBUG_STEP_DECREMENT 500

static uint16_t longPressCount = 0;
static bool allowLongPress = true;


//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void initBtn(void)
{
    initButtons();
    initSwitch();
}


//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void btnUpdateState()
{
    updateButtons();
    updateSwitch();

    displayMode_t currentDisplayMode = returnDisplayMode();

    // Changing screens
    if ( checkButton(LEFT) == PUSHED ) {
        updateDisplayMode((returnDisplayMode() + 1) % DISPLAY_NUM_STATES);
    } else if ( checkButton(RIGHT) == PUSHED ) {
        // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
        if ( returnDisplayMode() > 0 ) {
            updateDisplayMode(returnDisplayMode() - 1);
        } else {
            updateDisplayMode(DISPLAY_NUM_STATES - 1);
        }
    }

    // Enable/Disable test mode
    if (isSwitchUp()) {
        updateDebugMode(true);
    } else {
        updateDebugMode(false);
    }


    // Usage of UP and DOWN buttons
    if ( returnDebugMode() ) {
        // TEST MODE OPERATION
        if (checkButton(UP) == PUSHED) {
            updateStepsTaken(returnStepsTaken() + DEBUG_STEP_INCREMENT);
        }

        if (checkButton(DOWN) == PUSHED) {
            if ( returnStepsTaken() >= DEBUG_STEP_DECREMENT ) {
                updateStepsTaken(returnStepsTaken() - DEBUG_STEP_DECREMENT);
            } else {
                updateStepsTaken(0);
            }
        }


    } else {
        // NORMAL OPERATION

        // Changing units
        if (checkButton(UP) == PUSHED) {
            if ( returnDisplayUnits() == UNITS_SI ) {
                updateDisplayUnits(UNITS_ALTERNATE);
            } else {
                updateDisplayUnits(UNITS_SI);
            }
        }

        // Resetting steps and updating goal with long and short presses
        if ((isDown(DOWN) == true) && (currentDisplayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
            longPressCount++;
            if (longPressCount >= LONG_PRESS_CYCLES) {
                updateStepsTaken(0);
                flashMessage("Reset!");
            }
        } else {
            if ((currentDisplayMode == DISPLAY_SET_GOAL) && checkButton(DOWN) == PUSHED) {
                updateCurrentGoal(returnNewGoal());
                updateDebugMode(DISPLAY_STEPS);

                allowLongPress = false; // Hacky solution: Protection against double-registering as a short press then a long press
            }
            longPressCount = 0;
        }

        if (checkButton(DOWN) == RELEASED) {
            allowLongPress = true;
        }
    }
}


