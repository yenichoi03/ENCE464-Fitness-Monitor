#ifndef STEP_COUNTER_MAIN_H_
#define STEP_COUNTER_MAIN_H_

// *******************************************************
// i2c_driver.h
//
// Includes device state management, display modes, units, 
// and constants used throughout the source code.
// ENCE464-FitnessMonitor
//
// Author: Yeni Choi, Seamus Tanner, Shenal Herath 
//
// *******************************************************

#define MAX_STR_LEN 16
#define M_PER_STEP 9/10

#define SERIAL_PLOTTING_ENABLED 1
#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_HZ 5
#define RATE_SERIAL_PLOT_HZ 100

typedef enum {
    DISPLAY_STEPS = 0,
    DISPLAY_DISTANCE,
    DISPLAY_SET_GOAL,
    DISPLAY_NUM_STATES, // Automatically enumerates to the number of display states there can be
} displayMode_t;


typedef enum {
    UNITS_SI = 0,       // Steps  /km
    UNITS_ALTERNATE,    // Percent/miles
    UNITS_NUM_TYPES,
} displayUnits_t;


typedef struct {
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
} deviceStateInfo_t;



void flashMessage(char* toShow);

#endif /* STEP_COUNTER_MAIN_H_ */
