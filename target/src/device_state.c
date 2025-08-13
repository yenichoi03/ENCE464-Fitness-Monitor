#include "device_state.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define TARGET_DISTANCE_DEFAULT 1000
#define MAX_STR_LEN 16

struct deviceStateInfo{
    uint32_t stepsTaken;
    uint32_t currentGoal;       // Goal the user is aiming for
    uint32_t newGoal;           // Value from the potentiometer, processed to give a new goal
    bool debugMode;             // Is enable/disable debug functionality
    displayMode_t displayMode;
    displayUnits_t displayUnits;
    unsigned long workoutStartTick;

    // For displaying temporary messages over the top of everything else
    char *flashMessage;
    unsigned long flashTicksLeft;
};

static deviceStateInfo_t deviceState;


void initDeviceState(void) 
{
    deviceState.displayMode = DISPLAY_STEPS;
    deviceState.stepsTaken = 0;
    deviceState.currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState.debugMode = false;
    deviceState.displayUnits= UNITS_SI;
    deviceState.workoutStartTick = 0;
    deviceState.flashTicksLeft = 0;
    deviceState.flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));
}


uint32_t returnStepsTaken(void)
{
    return (deviceState.stepsTaken);
}

uint32_t returnCurrentgoal(void)
{
    return (deviceState.currentGoal);
}

uint32_t returnNewGoal(void)
{
    return (deviceState.newGoal);
}

bool returnDebugMode(void)
{
    return (deviceState.debugMode);
}

displayMode_t returnDisplayMode(void)
{
    return (deviceState.displayMode);
}

displayUnits_t returnDisplayUnits(void)
{
    return (deviceState.displayUnits);
}

char* returnFlashMessage(void) 
{
    return (deviceState.flashMessage);
}

unsigned long returnWorkoutStartTick(void)
{
    return (deviceState.workoutStartTick);
}

unsigned long returnFlashTicksLeft(void)
{
    return (deviceState.flashTicksLeft);
}

void updateDisplayMode(displayMode_t displayMode)
{
    deviceState.displayMode = displayMode;
}

void updateCurrentGoal(uint32_t currentGoal)
{
    deviceState.currentGoal = currentGoal;
}

void updateNewGoal(uint32_t newGoal)
{
    deviceState.newGoal = newGoal;
}

void updateDebugMode(bool debugMode)
{
    deviceState.debugMode = debugMode; 
}

void updateDisplayUnits(displayUnits_t displayUnits)
{
    deviceState.displayUnits = displayUnits;
}

void updateWorkoutStartTick(unsigned long workoutStartTick)
{
    deviceState.workoutStartTick = workoutStartTick;
}

void updateFlashTicksLeft(unsigned long flashTicksLeft)
{
    deviceState.flashTicksLeft = flashTicksLeft;
}

void updateFlashMessage(uint8_t index, char toShow) 
{
    (deviceState.flashMessage)[index] = toShow; 
}

void updateStepsTaken(uint32_t stepsTaken)
{
    deviceState.stepsTaken = stepsTaken;
}

deviceStateInfo_t returnDeviceStateInfo()
{
    return deviceState;
}
