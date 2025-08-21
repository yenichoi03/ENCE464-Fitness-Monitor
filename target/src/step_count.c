/*******************************************
 * step_count.c
 *
 * Handles the step counting logic for the
 * fitness tracker
 *
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/

#include <stdint.h>
#include <stdbool.h>

#include "math.h"
#include "device_state.h"
#include "display.h"
#include "step_count.h"

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235

// static uint8_t stepHigh = false;


void stepCountUpdate(int16_t* acc)
{
    uint16_t combined = sqrt(acc[0] * acc[0] + acc[1] * acc[1] + acc[2] * acc[2]);

    if ( combined >= STEP_THRESHOLD_HIGH && !returnStepHigh() ) {
        updateStepHigh(true);
        updateStepsTaken(returnStepsTaken() + 1);

        // flash a message if the user has reached their goal
        if ( returnStepsTaken() == returnCurrentGoal() && returnFlashTicksLeft() == 0 ) {
            flashMessage("Goal reached!");
        }
    } else if ( combined <= STEP_THRESHOLD_LOW ) {
        updateStepHigh(false);
    }
}
