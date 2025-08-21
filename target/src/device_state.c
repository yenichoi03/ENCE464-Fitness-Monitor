/*******************************************
 * device_state.c
 *
 * Defines device state type which can be written and read to 
 * by functions which encapsulate the data type from being globally seen. 
 * Read and write functionality is protected with mutex blocking 
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include <semphr.h>

#ifdef UNIT_TEST
#include "freertos_mocks/freertos_mock.h"
#endif

#include "device_state.h"


struct deviceStateInfo {
    uint32_t stepsTaken;
    uint32_t distanceTravelledMetres;
    uint32_t currentGoal;  // Goal the user is aiming for
    uint32_t newGoal;      // Value from the potentiometer, processed to give a new goal
    bool debugMode;        // Is enable/disable debug functionality
    bool stepHigh;
    bool debugModeOverride;
    displayMode_t displayMode;
    displayUnits_t displayUnits;
    unsigned long workoutStartTick;
    unsigned long elapsedTimeMS;

    // For displaying temporary messages over the top of everything else
    char *flashMessage;
    unsigned long flashTicksLeft;
};

static deviceStateInfo_t deviceState;
static SemaphoreHandle_t deviceStateMutex;
static SemaphoreHandle_t elapsedTimeMutex;

void initDeviceState(void)
{
    deviceState.displayMode = DISPLAY_STEPS;
    deviceState.stepsTaken = 0;
    deviceState.distanceTravelledMetres = 0;
    deviceState.currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState.debugMode = false;
    deviceState.stepHigh = false;
    deviceState.debugModeOverride = false;
    deviceState.displayUnits = UNITS_SI;
    deviceState.workoutStartTick = 0;
    deviceState.flashTicksLeft = 0;
    deviceState.elapsedTimeMS = 0;
    deviceState.flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));

    deviceStateMutex = xSemaphoreCreateMutex();
    elapsedTimeMutex = xSemaphoreCreateMutex();
}

bool returnDebugModeOverride(void)
{
    return deviceState.debugModeOverride;
}

bool returnStepHigh(void)
{
    return deviceState.stepHigh;
}

unsigned long returnElapsedTimeMS(void)
{
    return deviceState.elapsedTimeMS;
}

uint32_t returnStepsTaken(void)
{
    return (deviceState.stepsTaken);
}

uint32_t returnDistanceTravelledMetres(void)
{
    return (deviceState.distanceTravelledMetres);
}

uint32_t returnCurrentGoal(void)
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

char *returnFlashMessage(void)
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

deviceStateInfo_t returnDeviceStateInfo()
{
    return deviceState;
}

void updateDisplayMode(displayMode_t displayMode)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.displayMode = displayMode;
    xSemaphoreGive(deviceStateMutex);
}

void updateCurrentGoal(uint32_t currentGoal)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.currentGoal = currentGoal;
    xSemaphoreGive(deviceStateMutex);
}

void updateNewGoal(uint32_t newGoal)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.newGoal = newGoal;
    xSemaphoreGive(deviceStateMutex);
}

void updateDebugMode(bool debugMode)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.debugMode = debugMode;
    xSemaphoreGive(deviceStateMutex);
}

void updateDisplayUnits(displayUnits_t displayUnits)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.displayUnits = displayUnits;
    xSemaphoreGive(deviceStateMutex);
}

void updateWorkoutStartTick(unsigned long workoutStartTick)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.workoutStartTick = workoutStartTick;
    xSemaphoreGive(deviceStateMutex);
}

void updateFlashTicksLeft(unsigned long flashTicksLeft)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.flashTicksLeft = flashTicksLeft;
    xSemaphoreGive(deviceStateMutex);
}

void updateFlashMessage(uint8_t index, char toShow)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    (deviceState.flashMessage)[index] = toShow;
    xSemaphoreGive(deviceStateMutex);
}

void updateStepsTaken(uint32_t stepsTaken)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.stepsTaken = stepsTaken;
    xSemaphoreGive(deviceStateMutex);
}

void updateDistanceTravelledMetres(uint32_t distanceTravelledMetres)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.distanceTravelledMetres = distanceTravelledMetres;
    xSemaphoreGive(deviceStateMutex);
}

void updateElapsedTimeMS(unsigned long elapsedTimeMS)
{
    xSemaphoreTake(elapsedTimeMutex, portMAX_DELAY);
    deviceState.elapsedTimeMS = elapsedTimeMS;
    xSemaphoreGive(elapsedTimeMutex);
}

void updateStepHigh(bool stepHigh)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.stepHigh = stepHigh;
    xSemaphoreGive(deviceStateMutex);
}

void updateDebugModeOverride(bool debugModeOverride)
{
    xSemaphoreTake(deviceStateMutex, portMAX_DELAY);
    deviceState.debugModeOverride = debugModeOverride;
    xSemaphoreGive(deviceStateMutex);
}