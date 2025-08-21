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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "device_state.h"
#include "display_hal.h"
#include "settings.h"

#include "display.h"


/*******************************************
 *      Constants & Static Variables
 *******************************************/
#define MS_TO_KMH 36/10
#define TIME_UNIT_SCALE 60
#define FLASH_MESSAGE_TIME 3/2 // seconds

static int DISPLAY_WIDTH = 1;

/*******************************************
 *      Local Prototypes
 *******************************************/

/**
 * @brief Display a value, with a prefix and suffix
 * 
 *  Can optionally divide the value by 1000, to mimic floats without actually having to use them
 */
static void displayValue(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting);

/**
 * @brief Display a given number of seconds, formatted as mm:ss or hh:mm:ss
 */
static void displayTime(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment);

/**
 * @brief Responsible for displaying steps in display step state.
 */
static void displaySteps(uint16_t secondsElapsed);

/**
 * @brief Responsible for displaying distance in display distance state.
 */
static void displayDistance(uint16_t secondsElapsed);

/**
 * @brief Responsible for displaying the set goal in set goal state.
 */
static void displaySetGoal(void);


/*******************************************
 *      Display Functions
 *******************************************/

void initDisplay(void)
{
    DISPLAY_WIDTH = displayHalInit();
}

void displayUpdate(uint16_t secondsElapsed)
{
    // Check for flash message override
    if ( returnFlashTicksLeft() != 0 ) {
        displayHalFlashMessage(returnFlashMessage());
        return;
    }
    switch (returnDisplayMode()) {
    case DISPLAY_STEPS:
        displaySteps(secondsElapsed);
        break;
    case DISPLAY_DISTANCE:
        displayDistance(secondsElapsed);
        break;
    case DISPLAY_SET_GOAL:
        displaySetGoal();
        break;  
    }
}


/*******************************************
 *      Display State Functions
 *******************************************/

static void displayDistance(uint16_t secondsElapsed)
{
    displayTime("Time:", secondsElapsed, 1, ALIGN_CENTRE);
    uint32_t mTravelled = returnStepsTaken() * M_PER_STEP;
    updateDistanceTravelledMetres(mTravelled);

    // Protection against division by zero
    uint16_t speed = 0;
    if (secondsElapsed != 0) {
        speed = (mTravelled / secondsElapsed) * MS_TO_KMH; // in km/h
    } else {
        speed = mTravelled * MS_TO_KMH; // if zero seconds elapsed, act as if it's at least one
    }

    if (returnDisplayUnits() == UNITS_SI) {
        displayValue("Dist:", "km", mTravelled, 0, ALIGN_CENTRE, true);
        displayValue("Speed", "kph", speed, 2, ALIGN_CENTRE, false);
    } else {
        displayValue("Dist:", "mi", mTravelled * KM_TO_MILES, 0, ALIGN_CENTRE, true);
        displayValue("Speed", "mph", speed * KM_TO_MILES, 2, ALIGN_CENTRE, false);
    }
}



static void displaySteps(uint16_t secondsElapsed)
{
    displayLine("", 0, ALIGN_CENTRE); // Clear the top line
    if (returnDisplayUnits() == UNITS_SI) {
        displayValue("", "steps", returnStepsTaken(), 1, ALIGN_CENTRE, false);
    } else {
        displayValue("", "% of goal", returnStepsTaken() * 100 / returnCurrentGoal(), 1, ALIGN_CENTRE, false);
    }
    displayTime("Time:", secondsElapsed, 2, ALIGN_CENTRE);
}



static void displaySetGoal(void)
{
    displayLine("Set goal:", 0, ALIGN_CENTRE);
    displayValue("Current:", "", returnCurrentGoal(), 2, ALIGN_CENTRE, false);

    // Display the step/distance preview
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    uint16_t distance = returnNewGoal() * M_PER_STEP;
    if (returnDisplayUnits() != UNITS_SI) {
        distance = distance * KM_TO_MILES;
    }

    // if <10 km/miles, use a decimal point. Otherwise display whole units (to save space)
    if (distance < 10*1000) {
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%ld stps/%d.%01d%s", returnNewGoal(), distance / 1000, (distance % 1000) / 100, returnDisplayUnits() == UNITS_SI ? "km" : "mi");
    } else {
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%ld stps/%d%s", returnNewGoal(), distance / 1000, returnDisplayUnits() == UNITS_SI ? "km" : "mi");
    }

    displayLine(toDraw, 1, ALIGN_CENTRE);
}


/*******************************************
 *      Local Functions
 *******************************************/

static void displayValue(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting)
{
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs

    if (thousandsFormatting) {
        // Print a number/1000 to 3dp, with decimal point and sign
        // Use a mega cool ternary operator to decide whether to use a minus sign
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%s%c%d.%03d %s", prefix, value < 0 ? '-' : ' ', abs(value / 1000), abs(value) % 1000, suffix);
    } else {
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%s %ld %s", prefix, value, suffix);  // Can use %4d if we want uniform spacing
    }

    displayLine(toDraw, row, alignment);
}


static void displayTime(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment)
{
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    uint16_t minutes = (time / TIME_UNIT_SCALE) % TIME_UNIT_SCALE;
    uint16_t seconds = time % TIME_UNIT_SCALE;
    uint16_t hours =   time / (TIME_UNIT_SCALE * TIME_UNIT_SCALE);

    if (hours == 0) {
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%s %01d:%02d", prefix, minutes, seconds);
    } else {
        snprintf(toDraw, DISPLAY_WIDTH + 1, "%s %01d:%02d:%02d", prefix, hours, minutes, seconds);
    }

    displayLine(toDraw, row, alignment);
}

void flashMessage(char* toShow)
{
    updateFlashTicksLeft(RATE_DISPLAY_HZ * FLASH_MESSAGE_TIME); // This sets flashTicksLeft to the number of update ticks before the message disappears. 

    uint8_t i = 0;
    while (toShow[i] != '\0' && i < MAX_STR_LEN) { // Sets a buffer to show the characters in the message
        updateFlashMessage(i, toShow[i]);

        i++;
    }
    updateFlashMessage(i, '\0');
}