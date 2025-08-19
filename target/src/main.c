/*
 * Step_Counter_Main.c
 *
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include <queue.h>
#include "ADC_read.h"
#include "UART_serial_plotter.h"
#include "device_state.h"
#include "display.h"
#include "accl_read.h"
#include "user_input.h"
#include "step_count.h"
#include "serial_hal_uart.h"
#include "clock_hal.h"
#include "task.h"
#include "settings.h"

/**********************************************************
 * Constants and types
 **********************************************************/
#define RATE_SYSTICK_HZ 1000
#define RATE_IO_PERIOD RATE_SYSTICK_HZ / RATE_IO_HZ
#define RATE_ACCL_PERIOD RATE_SYSTICK_HZ / RATE_ACCL_HZ
#define RATE_DISPLAY_PERIOD RATE_SYSTICK_HZ / RATE_DISPLAY_HZ

#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_PERIOD RATE_SYSTICK_HZ / RATE_SERIAL_PLOT_HZ
#endif // SERIAL_PLOTTING_ENABLED


/*******************************************
 *      Local prototypes
 *******************************************/
void SysTickIntHandler (void);
void initClock (void);
void initSysTick (void);
void initDisplay (void);
void initAccl (void);
void getAcclData(int16_t *acceleration);
QueueHandle_t acclQueue;


/***********************************************************
 * Initialisation functions
 ***********************************************************/

/**
 * @brief Initialises the system clock
 */
void initClock (void)
{
    // Set the clock rate to 20 MHz
    clockHalInit();
}


/***********************************************************
 * Helper functions
 ***********************************************************/

/**
 * @brief Read the current systick value, without mangling the data
 */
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


void IOTask(void *pvParameters)
{   TickType_t xLastWakeTime;
    xLastWakeTime = xTaskGetTickCount();

    while(1) {

        xTaskDelayUntil(&xLastWakeTime, RATE_IO_PERIOD);
        inputUpdateState();
        pollADC();

        updateNewGoal(readADC() * POT_SCALE_COEFF);                                  // Set the new goal value, scaling to give the desired range
        updateNewGoal((returnNewGoal() / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING);  // Round to the nearest 100 steps
        if ( returnNewGoal() == 0 ) {                                                // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
            updateNewGoal(STEP_GOAL_ROUNDING);
        }
    }
}


void acclTask(void *pvParameters)
{
    initAccl();
    int16_t acc[3];
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;

    xLastWakeTime = xTaskGetTickCount();
    while(1) {

        xTaskDelayUntil(&xLastWakeTime, RATE_ACCL_PERIOD);
        getAcclData(acc);
        xQueueSend(acclQueue, acc, portMAX_DELAY);

        if (returnStepsTaken() == 0) {
            updateWorkoutStartTick(xTaskGetTickCount());
        }
    }
}

void displayTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;
    while(1) {
        
        /*xWasDelayed =*/ xTaskDelayUntil(&xLastWakeTime, RATE_DISPLAY_PERIOD);
        if (returnFlashTicksLeft()> 0) {
            updateFlashTicksLeft(returnFlashTicksLeft() - 1);
        }
        uint16_t secondsElapsed = (xTaskGetTickCount() - returnWorkoutStartTick())/RATE_SYSTICK_HZ;
        displayUpdate(secondsElapsed);
    }
}

void stepCountTask(void *pvParameters)
{   
    TickType_t xLastWakeTime;
    int16_t recievedAcclData[3];
    while(1) {
        xTaskDelayUntil(&xLastWakeTime, 1);

        if (xQueueReceive(acclQueue, recievedAcclData, portMAX_DELAY)) {
            stepCountUpdate(recievedAcclData);
        }
    }
}


void serialDebuggingTask(void *pvParameters)
{  
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;

    #ifdef SERIAL_PLOTTING_ENABLED
        // initSerialHal();
    #endif // SERIAL_PLOTTING_ENABLED

    while (1) {
        #ifdef SERIAL_PLOTTING_ENABLED
        xTaskDelayUntil(&xLastWakeTime, RATE_SERIAL_PLOT_PERIOD);
        #endif // SERIAL_PLOTTING_ENABLED

        // Send to USB via serial
        #ifdef SERIAL_PLOTTING_ENABLED
        plotSerial(returnStepsTaken(), 32, 5, 1);
        #endif // SERIAL_PLOTTING_ENABLED
    }
}

/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    initClock();
    initDisplay();
    initInput();
    initADC();
    initSerialHal();
    initDeviceState();

    acclQueue = xQueueCreate(ACCL_QUE_LENGTH, 3*sizeof(int16_t));
    xTaskCreate(&IOTask, "IOTask", IO_TASK_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(&acclTask, "acclTask", ACCL_TASK_STACK_SIZE, NULL, 3, NULL);
    xTaskCreate(&displayTask, "displayTask", DISPLAY_TASK_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(&stepCountTask, "stepCountTask", STEP_COUNT_TASK_STACK_SIZE, NULL, 3, NULL);
    // xTaskCreate(&serialDebuggingTask, "serialDebuggingTask", SERIAL_DEBUGGING_TASK_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();
    return 0; // Should never reach here

}






