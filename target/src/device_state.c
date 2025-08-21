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

static SemaphoreHandle_t deviceStateWriteMutex;
static SemaphoreHandle_t elapsedTimeMutex;
static SemaphoreHandle_t deviceStateReadMutex;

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

    deviceStateWriteMutex = xSemaphoreCreateMutex();
    elapsedTimeMutex = xSemaphoreCreateMutex();
    deviceStateReadMutex = xSemaphoreCreateMutex();
}

bool returnDebugModeOverride(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return deviceState.debugModeOverride;
    xSemaphoreGive(deviceStateReadMutex);
}

bool returnStepHigh(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return deviceState.stepHigh;
    xSemaphoreGive(deviceStateReadMutex);
}

unsigned long returnElapsedTimeMS(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return deviceState.elapsedTimeMS;
    xSemaphoreGive(deviceStateReadMutex);
}

uint32_t returnStepsTaken(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.stepsTaken);
    xSemaphoreGive(deviceStateReadMutex);
}

uint32_t returnDistanceTravelledMetres(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.distanceTravelledMetres);
    xSemaphoreGive(deviceStateReadMutex);
}

uint32_t returnCurrentGoal(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.currentGoal);
    xSemaphoreGive(deviceStateReadMutex);
}

uint32_t returnNewGoal(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.newGoal);
    xSemaphoreGive(deviceStateReadMutex);
}

bool returnDebugMode(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.debugMode);
    xSemaphoreGive(deviceStateReadMutex);
}

displayMode_t returnDisplayMode(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.displayMode);
    xSemaphoreGive(deviceStateReadMutex);
}

displayUnits_t returnDisplayUnits(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.displayUnits);
    xSemaphoreGive(deviceStateReadMutex);
}

char *returnFlashMessage(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.flashMessage);
    xSemaphoreGive(deviceStateReadMutex);
}

unsigned long returnWorkoutStartTick(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.workoutStartTick);
    xSemaphoreGive(deviceStateReadMutex);
}

unsigned long returnFlashTicksLeft(void)
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return (deviceState.flashTicksLeft);
    xSemaphoreGive(deviceStateReadMutex);
}

deviceStateInfo_t returnDeviceStateInfo()
{
    xSemaphoreTake(deviceStateReadMutex, portMAX_DELAY);
    return deviceState;
    xSemaphoreGive(deviceStateReadMutex);
}

void updateDisplayMode(displayMode_t displayMode)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.displayMode = displayMode;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateCurrentGoal(uint32_t currentGoal)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.currentGoal = currentGoal;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateNewGoal(uint32_t newGoal)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.newGoal = newGoal;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateDebugMode(bool debugMode)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.debugMode = debugMode;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateDisplayUnits(displayUnits_t displayUnits)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.displayUnits = displayUnits;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateWorkoutStartTick(unsigned long workoutStartTick)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.workoutStartTick = workoutStartTick;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateFlashTicksLeft(unsigned long flashTicksLeft)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.flashTicksLeft = flashTicksLeft;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateFlashMessage(uint8_t index, char toShow)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    (deviceState.flashMessage)[index] = toShow;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateStepsTaken(uint32_t stepsTaken)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.stepsTaken = stepsTaken;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateDistanceTravelledMetres(uint32_t distanceTravelledMetres)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.distanceTravelledMetres = distanceTravelledMetres;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateElapsedTimeMS(unsigned long elapsedTimeMS)
{
    xSemaphoreTake(elapsedTimeMutex, portMAX_DELAY);
    deviceState.elapsedTimeMS = elapsedTimeMS;
    xSemaphoreGive(elapsedTimeMutex);
}

void updateStepHigh(bool stepHigh)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.stepHigh = stepHigh;
    xSemaphoreGive(deviceStateWriteMutex);
}

void updateDebugModeOverride(bool debugModeOverride)
{
    xSemaphoreTake(deviceStateWriteMutex, portMAX_DELAY);
    deviceState.debugModeOverride = debugModeOverride;
    xSemaphoreGive(deviceStateWriteMutex);
}