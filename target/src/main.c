/*******************************************
 * main.c
 *
 * Main entry point for the fitness monitor
 * application. Holds the definitions for all RTOS
 * tasks, and initialises the system
 *
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 *
 ******************************************/

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ADC_read.h"
#include "accl_read.h"
#include "clock_hal.h"
#include "device_state.h"
#include "display.h"
#include "driverlib/sysctl.h"
#include "serial_hal.h"
#include "FreeRTOS.h"
#include <queue.h>
#include <task.h>

#include "clock_hal.h"
#include "serial_sender.h"
#include "settings.h"
#include "step_count.h"
#include "task.h"
#include "user_input.h"

/*******************************************
 *      Local prototypes
 *******************************************/
void SysTickIntHandler(void);
void initClock(void);
void initSysTick(void);
void initDisplay(void);
void initAccl(void);
void getAcclData(int16_t *acceleration);
QueueHandle_t acclQueue;

/***********************************************************
 * Initialisation functions
 ***********************************************************/

/**
 * @brief Initialises the system clock
 */
void initClock(void)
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

/**
 * @brief Called by FreeRTOS if an assertion has failed
 */
void vAssertCalled(const char *pcFile, unsigned long ulLine)
{
    (void)pcFile;  // unused
    (void)ulLine;  // unused
    while ( true )
        ;
}

/**
 * @brief Task to handle the physical I/O of the fitness tracker
 */
void IOTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    xLastWakeTime = xTaskGetTickCount();

    while ( 1 ) {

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

/**
 * @brief Task to handle the polling of the accelerometer and sending the acquired data to the a queue
 */
void acclTask(void *pvParameters)
{
    initAccl();
    int16_t acc[3];
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;

    xLastWakeTime = xTaskGetTickCount();
    while ( 1 ) {

        xTaskDelayUntil(&xLastWakeTime, RATE_ACCL_PERIOD);
        getAcclData(acc);
        xQueueSend(acclQueue, acc, portMAX_DELAY);

        if ( returnStepsTaken() == 0 ) {
            updateWorkoutStartTick(xTaskGetTickCount());
        }
    }
}

/**
 * @brief Task to handle updating the display and calculating the elapsed time
 */
void displayTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;

    unsigned long timeMS = 0;

    while ( 1 ) {

        /*xWasDelayed =*/xTaskDelayUntil(&xLastWakeTime, RATE_DISPLAY_PERIOD);
        if ( returnFlashTicksLeft() > 0 ) {
            updateFlashTicksLeft(returnFlashTicksLeft() - 1);
        }
        timeMS = xTaskGetTickCount() - returnWorkoutStartTick();
        updateElapsedTimeMS(timeMS);
        uint16_t secondsElapsed = timeMS / RATE_SYSTICK_HZ;
        displayUpdate(secondsElapsed);
    }
}

/**
 * @brief Task to handle the step detection and counting
 */
void stepCountTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    int16_t recievedAcclData[3];
    while ( 1 ) {
        xTaskDelayUntil(&xLastWakeTime, 1);

        if ( xQueueReceive(acclQueue, recievedAcclData, portMAX_DELAY) ) {
            stepCountUpdate(recievedAcclData);
        }
    }
}

/**
 * @brief Task to handle serial debugging and plotting of data
 */
void serialDebuggingTask(void *pvParameters)
{
    TickType_t xLastWakeTime;
    // BaseType_t xWasDelayed;

#ifdef SERIAL_PLOTTING_ENABLED
    // initSerialHal();
#endif  // SERIAL_PLOTTING_ENABLED

    while ( 1 ) {
#ifdef SERIAL_PLOTTING_ENABLED
        xTaskDelayUntil(&xLastWakeTime, RATE_SERIAL_PLOT_PERIOD);
#endif  // SERIAL_PLOTTING_ENABLED

// Send to USB via serial
#ifdef SERIAL_PLOTTING_ENABLED
        plotSerial(returnStepsTaken(), 32, 5, 1);
#endif  // SERIAL_PLOTTING_ENABLED
    }
}

/**
 * @brief Task to handle receiving commands from the serial interface and processing them
 */
void serialJSONMessageTask(void *pvParameters)
{
    TickType_t xLastWakeTime;

    static char commandBuffer[COMMAND_BUFFER_SIZE];
    static uint8_t bufferIndex = 0;

    while ( 1 ) {
        xTaskDelayUntil(&xLastWakeTime, RATE_SERIAL_MESSAGE_PERIOD);

        uint32_t receivedChar = readChar();
        if ( receivedChar != -1 && bufferIndex < COMMAND_BUFFER_SIZE ) {
            commandBuffer[bufferIndex++] = receivedChar;

        } else if ( (receivedChar == -1) && (bufferIndex > 0) && (bufferIndex < COMMAND_BUFFER_SIZE) ) {
            if ( commandBuffer[bufferIndex - 1] == '\n' || commandBuffer[bufferIndex - 1] == '\r' ) {
                commandBuffer[bufferIndex - 1] = '\0';
            }
            receiveCommands(commandBuffer);
            bufferIndex = 0;
            memset(commandBuffer, '\0', COMMAND_BUFFER_SIZE);

        } else if ( (receivedChar == -1) && (bufferIndex >= COMMAND_BUFFER_SIZE) ) {
            sendJSONErrorMessage("Invalid command or command is too long.");
            memset(commandBuffer, '\0', COMMAND_BUFFER_SIZE);
        }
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

    acclQueue = xQueueCreate(ACCL_QUE_LENGTH, 3 * sizeof(int16_t));
    xTaskCreate(&IOTask, "IOTask", IO_TASK_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(&acclTask, "acclTask", ACCL_TASK_STACK_SIZE, NULL, 3, NULL);
    xTaskCreate(&displayTask, "displayTask", DISPLAY_TASK_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(&stepCountTask, "stepCountTask", STEP_COUNT_TASK_STACK_SIZE, NULL, 3, NULL);
    xTaskCreate(&serialJSONMessageTask, "serialJSONMessageTask", SERIAL_MESSAGE_STACK_SIZE, NULL, 2, NULL);
    // xTaskCreate(&serialDebuggingTask, "serialDebuggingTask", SERIAL_DEBUGGING_TASK_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();
    return 0;  // Should never reach here
}
