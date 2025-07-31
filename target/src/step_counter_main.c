/*
 * Step_Counter_Main.c
 *
 *  Created on: 23/03/2022
 *      Authors: Matthew Suter, Daniel Rabbidge, Timothy Preston-Marshall
 *
 *  Main code for the ENCE361 step counter project
 *
 *  FitnessThur9-1
 */

// Comment this out to disable serial plotting
// #define SERIAL_PLOTTING_ENABLED


#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/debug.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils/ustdlib.h"
#include "acc.h"
#include "math.h"
#include "ADC_read.h"

#ifdef SERIAL_PLOTTING_ENABLED
#include "serial_sender.h"
#endif //SERIAL_PLOTTING_ENABLED

#include "accl_manager.h"
#include "display_manager.h"
#include "button_manager.h"
#include "freertos.h"
#include "task.h"

#include "step_counter_main.h"

/**********************************************************
 * Constants and types
 **********************************************************/
#define RATE_SYSTICK_HZ 1000
#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_UPDATE_HZ 5
#define FLASH_MESSAGE_TIME 3/2 // seconds

#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_HZ 100
#endif // SERIAL_PLOTTING_ENABLED


#define STEP_GOAL_ROUNDING 100
#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235

#define TARGET_DISTANCE_DEFAULT 1000

#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

/*******************************************
 *      Local prototypes
 *******************************************/
void SysTickIntHandler (void);
void initClock (void);
void initSysTick (void);
void initDisplay (void);
void initAccl (void);
vector3_t getAcclData (void); // This is a struct representing (x,y,z) data



/*******************************************
 *      Globals
 *******************************************/


deviceStateInfo_t deviceState; // Stored as one global so it can be accessed by other helper libs within this main module


/***********************************************************
 * Initialisation functions
 ***********************************************************/
<<<<<<< HEAD
=======
void SysTickIntHandler (void)
{
    // This is used to track elapsed time by incrementing every time the SysTick timer interrupt is called. 
    ticksElapsed++;
}

>>>>>>> main


void initClock (void)
{
    // Set the clock rate to 20 MHz
<<<<<<< HEAD
    SysCtlClockSet (SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);
}


=======
    // This initialises the system clock by using the main oscillator and PLL 
    SysCtlClockSet (SYSCTL_SYSDIV_10 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ); // 
}



void initSysTick (void)
{
    // Set up the period for the SysTick timer.  The SysTick timer period is
    // set as a function of the system clock.
    SysTickPeriodSet (SysCtlClockGet () / RATE_SYSTICK_HZ); // This is (20MHz / 1000) = 1ms intervals 
    //
    // Register the interrupt handler (ISR)
    SysTickIntRegister (SysTickIntHandler);
    //
    // Enable interrupt and device
    // This generates periodic interrupts at a frequency set by RATE_SYSTICK_HZ
    SysTickIntEnable ();
    SysTickEnable ();
}



>>>>>>> main
/***********************************************************
 * Helper functions
 ***********************************************************/

 // Read the current systick value, without mangling the data
unsigned long readCurrentTick(void)
{
    return xTaskGetTickCount();
}

void vAssertCalled( const char * pcFile, unsigned long ulLine ) 
{
    (void)pcFile; // unused
    (void)ulLine; // unused
    while (true);
}

// Flash a message onto the screen, overriding everything else
void flashMessage(char* toShow)
{
    deviceState.flashTicksLeft = RATE_DISPLAY_UPDATE_HZ * FLASH_MESSAGE_TIME; // This sets flashTicksLeft to the number of update ticks before the message disappears. 

    uint8_t i = 0;
    while (toShow[i] != '\0' && i < MAX_STR_LEN) { // Sets a buffer to show the characters in the message
        (deviceState.flashMessage)[i] = toShow[i];

        i++;
    }

    deviceState.flashMessage[i] = '\0';
}



void IOTask(void *pvParameters)
{   TickType_t xLastWakeTime;
    BaseType_t xWasDelayed;
    xLastWakeTime = xTaskGetTickCount();

    while(1) {
        //            updateSwitch();
        xWasDelayed = xTaskDelayUntil(&xLastWakeTime, RATE_IO_HZ);
        btnUpdateState(&deviceState);
        pollADC();

        deviceState.newGoal = readADC() * POT_SCALE_COEFF; // Set the new goal value, scaling to give the desired range
        deviceState.newGoal = (deviceState.newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING; // Round to the nearest 100 steps
        if (deviceState.newGoal == 0) { // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
            deviceState.newGoal = STEP_GOAL_ROUNDING;
        }
    }
}


void acclTask(void *pvParameters)
{   
    vector3_t acc;
    uint8_t stepHigh = false;
    TickType_t xLastWakeTime;
    BaseType_t xWasDelayed;

    xLastWakeTime = xTaskGetTickCount();
    while(1) {

        xWasDelayed = xTaskDelayUntil(&xLastWakeTime, RATE_ACCL_HZ);

        acc = acclGet();

        uint16_t combined = sqrt(acc.x*acc.x + acc.y*acc.y + acc.z*acc.z);

        if (combined >= STEP_THRESHOLD_HIGH && stepHigh == false) {
            stepHigh = true;
            deviceState.stepsTaken++;

            // flash a message if the user has reached their goal
            if (deviceState.stepsTaken == deviceState.currentGoal && deviceState.flashTicksLeft == 0) {
                flashMessage("Goal reached!");
            }

        } else if (combined <= STEP_THRESHOLD_LOW) {
            stepHigh = false;
        }

        // Don't start the workout until the user begins walking
        if (deviceState.stepsTaken == 0) {
            deviceState.workoutStartTick = xTaskGetTickCount();
        }
    }
}

void displayTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    BaseType_t xWasDelayed;
    while(1) {
        
        xWasDelayed = xTaskDelayUntil(&xLastWakeTime, RATE_DISPLAY_UPDATE_HZ);
        if (deviceState.flashTicksLeft > 0) {
            deviceState.flashTicksLeft--;
        }

        uint16_t secondsElapsed = (xTaskGetTickCount() - deviceState.workoutStartTick)/RATE_SYSTICK_HZ;
        displayUpdate(deviceState, secondsElapsed);
    }
}

void serialDebuggingTask(void *pvParameters)
{  
    TickType_t xLastWakeTime;
    BaseType_t xWasDelayed;

    #ifdef SERIAL_PLOTTING_ENABLED
        SerialInit ();
    #endif // SERIAL_PLOTTING_ENABLED

    while (1) {
        #ifdef SERIAL_PLOTTING_ENABLED
        xWasDelayed = xTaskDelayUntil(&xLastWakeTime, RATE_SERIAL_PLOT_HZ);
        unsigned long lastSerialProcess = 0;
        #endif // SERIAL_PLOTTING_ENABLED

        // Send to USB via serial
        #ifdef SERIAL_PLOTTING_ENABLED
        SerialPlot(deviceState.stepsTaken, mean.x, mean.y, mean.z);
        #endif // SERIAL_PLOTTING_ENABLED
    }
}





/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    initClock();
    displayInit();
    btnInit();
    acclInit();
    initADC();

    deviceState.displayMode = DISPLAY_STEPS;
    deviceState.stepsTaken = 0;
    deviceState.currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState.debugMode = false;
    deviceState.displayUnits= UNITS_SI;
    deviceState.workoutStartTick = 0;
    deviceState.flashTicksLeft = 0;
    deviceState.flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));

    xTaskCreate(&IOTask, "IOTask", 512, NULL, 2, NULL);
    xTaskCreate(&acclTask, "acclTask", 512, NULL, 3, NULL);
    xTaskCreate(&displayTask, "displayTask", 512, NULL, 2, NULL);
    xTaskCreate(&serialDebuggingTask, "serialDebuggingTask", 512, NULL, 1, NULL);

    vTaskStartScheduler();
    return 0; // Should never reach here

}






