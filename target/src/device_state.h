#ifndef DEVICE_STATE_H_
#define DEVICE_STATE_H_

#include <stdint.h>
#include <stdbool.h>

#define TARGET_DISTANCE_DEFAULT 1000
#define MAX_STR_LEN 16

/**
 * @brief Defines the display units
 */
typedef enum displayUnits {
    UNITS_SI = 0,     // Steps  /km
    UNITS_ALTERNATE,  // Percent/miles
    UNITS_NUM_TYPES,
} displayUnits_t;

/**
 * @brief Defines the dispaly mode types
 */
typedef enum displayMode {
    DISPLAY_STEPS = 0,
    DISPLAY_DISTANCE,
    DISPLAY_SET_GOAL,
    DISPLAY_NUM_STATES,  // Automatically enumerates to the number of display states there can be
} displayMode_t;

/**
 * @brief Defines the whole system state
 */
typedef struct deviceStateInfo deviceStateInfo_t;

/**
 * @brief Initialises the device state of the step counter 
 */
void initDeviceState(void);


uint32_t returnStepsTaken(void);
uint32_t returnCurrentGoal(void);
uint32_t returnNewGoal(void);
bool returnDebugMode(void);
displayMode_t returnDisplayMode(void);
displayUnits_t returnDisplayUnits(void);
char* returnFlashMessage(void);
unsigned long returnFlashTicksLeft(void);
unsigned long returnWorkoutStartTick(void);
uint32_t returnDistanceTravelledMetres(void);
unsigned long returnElapsedTimeMS(void);
bool returnStepHigh(void);

void updateCurrentGoal(uint32_t currentGoal);
void updateNewGoal(uint32_t newGoal);
void updateDebugMode(bool debugMode);
void updateDisplayMode(displayMode_t displayMode);
void updateDisplayUnits(displayUnits_t displayUnits);
void updateWorkoutStartTick(unsigned long workoutStartTick);
void updateFlashTicksLeft(unsigned long flashTicksLeft);
void updateFlashMessage(uint8_t index, char toShow);
void updateStepsTaken(uint32_t stepsTaken);
void updateDistanceTravelledMetres(uint32_t distanceTravelledMetres);
void updateElapsedTimeMS(unsigned long elapsedTimeMS);
void updateStepHigh(bool stepHigh);

deviceStateInfo_t returnDeviceStateInfo();

#endif /*DEVICE_STATE_H_*/