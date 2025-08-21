/*******************************************
 * user_input.c
 *
 * Provides the functionality for user inputs 
 * for the fitness monitor. Does not depend on 
 * buttons or switches for implementation.
 * 
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/

#include <stdbool.h>
#include <stdint.h>

#include "device_state.h"
#include "display.h"
#include "user_input_hal.h"
#include "user_input.h"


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
void initInput(void)
{
    inputHalInit();
}


//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void inputUpdateState()
{
    inputPoll();
    displayMode_t currentDisplayMode = returnDisplayMode();

    // Changing screens
    if ( inputCheckLeft()) {
        updateDisplayMode((returnDisplayMode() + 1) % DISPLAY_NUM_STATES);
    } else if (inputCheckRight()) {
        // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
        if ( returnDisplayMode() > 0 ) {
            updateDisplayMode(returnDisplayMode() - 1);
        } else {
            updateDisplayMode(DISPLAY_NUM_STATES - 1);
        }
    }

    // Enable/Disable test mode
    if (inputCheckDebug()) {
        updateDebugMode(true);
        updateDebugModeOverride(false);
    } else {
        updateDebugMode(false);
    }


    // Usage of UP and DOWN buttons
    if ( returnDebugMode() || returnDebugModeOverride() ) {
        // TEST MODE OPERATION
        if (inputCheckUp()) {
            updateStepsTaken(returnStepsTaken() + DEBUG_STEP_INCREMENT);
        }

        if (inputCheckDown()) {
            if ( returnStepsTaken() >= DEBUG_STEP_DECREMENT ) {
                updateStepsTaken(returnStepsTaken() - DEBUG_STEP_DECREMENT);
            } else {
                updateStepsTaken(0);
            }
        }


    } else {
        // NORMAL OPERATION

        // Changing units
        if (inputCheckUp()) {
            if ( returnDisplayUnits() == UNITS_SI ) {
                updateDisplayUnits(UNITS_ALTERNATE);
            } else {
                updateDisplayUnits(UNITS_SI);
            }
        }

        // Resetting steps and updating goal with long and short presses
        if (inputCheckDownHeld() && (currentDisplayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
            longPressCount++;
            if (longPressCount >= LONG_PRESS_CYCLES) {
                updateStepsTaken(0);
                flashMessage("Reset!");
            }
        } else {
            if ((currentDisplayMode == DISPLAY_SET_GOAL) && inputCheckDown()) {
                updateCurrentGoal(returnNewGoal());
                updateDebugMode(DISPLAY_STEPS);

                allowLongPress = false; // Hacky solution: Protection against double-registering as a short press then a long press
            }
            longPressCount = 0;
        }

        if (!inputCheckDown()) {
            allowLongPress = true;
        }
    }
}


