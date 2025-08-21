/*******************************************
 * serial_sender.c
 *
 * Handles processing commands and sending data
 * over serial back to the host
 *
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/


#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "serial_sender.h"
#include "serial_hal.h"
#include "device_state.h"
#include "display.h"

//--Circular Buffer
static char sendStr[MAX_SERIAL_STR_LEN + 1];
static char JSONBuffer[MAX_JSON_STR_LEN + 1];
static displayUnits_t currentUnits = UNITS_SI;

typedef enum commandType {
    COMMAND_SWITCH_UNITS = 0,
    COMMAND_SET_GOAL,
    COMMAND_RESET,
    COMMAND_PREFIX,
    COMMAND_GET_STATUS,
    COMMAND_SWITCH_MODE,
    COMMAND_SET_STEP_COUNT,
    COMMAND_GET_COMMANDS
} commandType_t;

static const char* const commandStrings[] = {
    [COMMAND_PREFIX] = "fm!",
    [COMMAND_GET_STATUS] = "fm!get",
    [COMMAND_SWITCH_UNITS] = "fm!switchUnits",
    [COMMAND_SET_GOAL] = "fm!setGoal",
    [COMMAND_SET_STEP_COUNT] = "fm!setStep",
    [COMMAND_SWITCH_MODE] = "fm!switchMode",
    [COMMAND_GET_COMMANDS] = "fm!getCommands",
    [COMMAND_RESET] = "fm!reset"};

// Send a string over serial
void sendSerial(char *pucBuffer)
{
    // Loop while there are more characters to send.
    while(*pucBuffer)
    {
        // Write the next character to the UART Tx FIFO.
        sendChar(pucBuffer);
        pucBuffer++;
    }
    memset(JSONBuffer, '\0', sizeof(JSONBuffer));
    memset(sendStr, '\0', sizeof(sendStr));
}

static void (*sendSerialFunc)(char *) = sendSerial;  // Function pointer for sendSerial behavior (used for tests)

void plotSerialTestFunc(void (*func)(char *))
{
    sendSerialFunc = func;
}

void sendSerialTestFunc(void (*func)(char*))
{
    sendSerialFunc = func;
}

// Plot four values over serial
void plotSerial(int16_t value1, int16_t value2, int16_t value3, int16_t value4)
{
    snprintf(sendStr, sizeof(sendStr), "%d, %d, %d, %d\n", value1, value2, value3, value4);
    sendSerialFunc(sendStr);
}


/* Requirement for V2.0*/

char* getCurrentMode(void)
{
    if ( returnDebugMode() || returnDebugModeOverride() ) {
        return "Test Mode";
    } else {
        return "Operational Mode";
    }
}

// Helper function for dysplaying custom types
char* getStepUnitString(displayUnits_t units) {
    switch (units) {
        case UNITS_SI: 
            return "steps";
        case UNITS_ALTERNATE: 
            return "%";
        default: 
            return "";
    }
}

char* getDistanceUnitString(displayUnits_t units) {
    switch (units) {
        case UNITS_SI:
            return "km";
        case UNITS_ALTERNATE: 
            return "miles";
        default: 
            return "Unknown";
    }
}

char* getCurrentScreenString(displayMode_t mode)
{
    switch (mode) {
        case DISPLAY_STEPS: 
            return "Steps";
        case DISPLAY_DISTANCE: 
            return "Distance";
        case DISPLAY_SET_GOAL: 
            return "Set Goal";
        default: 
            return "Unknown";
    }
}


void sendJSONOkMessage(displayUnits_t currentUnit)
{
    unsigned long timeMs = returnElapsedTimeMS();
    uint32_t distance = returnDistanceTravelledMetres() / 1000;  // Defaults to km
    uint32_t goalPercentage = returnStepsTaken() * 100 / returnCurrentGoal();
    char* goalReached = goalPercentage >= 100 ? "true" : "false";
    if ( currentUnits == UNITS_ALTERNATE ) {
        distance *= KM_TO_MILES;
    }

    snprintf(JSONBuffer, sizeof(JSONBuffer),
    "\n{\n"
    "\t\"Status\": \"ok\",\n"
    "\t\"Step Count\": %lu,\n"
    "\t\"Step Goal\": %lu,\n"
    "\t\"Percentage of Goal\": %lu,\n"
    "\t\"Goal Reached\": %s,\n"
    "\t\"Distance Travelled (%s)\": %lu,\n"
    "\t\"Step Units\": %s,\n"
    "\t\"Distance Units\": %s,\n"
    "\t\"Current Screen\": %s,\n"
    "\t\"Current Mode\": \"%s\",\n"
    "\t\"Time (ms)\": %lu\n"
    "}",
    returnStepsTaken(),
    returnCurrentGoal(),
    goalPercentage,
    goalReached,
    getDistanceUnitString(currentUnits),
    distance,
    getStepUnitString(currentUnits),
    getDistanceUnitString(currentUnits),
    getCurrentScreenString(returnDisplayMode()),
    getCurrentMode(),
    timeMs);

    sendSerialFunc(JSONBuffer);
}


void sendJSONErrorMessage(char *errorMessage)
{
    snprintf(JSONBuffer, sizeof(JSONBuffer),
             "{\"Status\": \"error\",\"Message\": \"%s\"}\n", errorMessage);
    sendSerialFunc(JSONBuffer);
}

void receiveCommands(char* command)
{
    if ( strncmp(command, commandStrings[COMMAND_PREFIX], strlen(commandStrings[COMMAND_PREFIX])) != 0 ) {
        sendJSONErrorMessage("Invalid prefix, please begin command with 'fm!'.");
        return;

    } else if ( (strcmp(command, commandStrings[COMMAND_SWITCH_UNITS]) == 0) ) {    
        if ( !returnDebugMode() ) {
            currentUnits = (currentUnits + 1) % UNITS_NUM_TYPES;
            updateDisplayUnits(currentUnits);
            snprintf(JSONBuffer, sizeof(JSONBuffer),
             "{\"Status\": \"ok\",\"Message\": Units switched to \"%s\" and \"%s\"}\n", getStepUnitString(currentUnits), getDistanceUnitString(currentUnits));
             sendSerialFunc(JSONBuffer);

        } else {
            sendJSONErrorMessage("Not in Operational Mode.");
        }
    } else if ( (strncmp(command, commandStrings[COMMAND_SET_GOAL], strlen(commandStrings[COMMAND_SET_GOAL])) == 0) ) { 
        const char* numberStr = command + strlen(commandStrings[COMMAND_SET_GOAL]);
        char* endPtr;
        long value = strtol(numberStr, &endPtr, 10);

        if ( endPtr == numberStr || value < 0 ) {
            sendJSONErrorMessage("Invalid goal value.");
        } else {
            uint32_t previousStepGoal = returnCurrentGoal();
            updateCurrentGoal(value);
            snprintf(JSONBuffer, sizeof(JSONBuffer),
             "{\"Status\": \"ok\",\"New Step Goal\": %lu, \"Previous Step Goal\": %lu}\n", returnCurrentGoal(), previousStepGoal);
             sendSerialFunc(JSONBuffer);
        }
    } else if ( strcmp(command, commandStrings[COMMAND_RESET]) == 0 ) { 
        updateStepsTaken(0);
        updateCurrentGoal(TARGET_DISTANCE_DEFAULT);
        flashMessage("Reset!");
        snprintf(JSONBuffer, sizeof(JSONBuffer), "{\"Status\": \"ok\",\"Message\": \"Reset!\"}\n");
        sendSerialFunc(JSONBuffer);
        // When reset, the step goal should be set to 1000. Need to fix this  
        return;

    } else if ( strcmp(command, commandStrings[COMMAND_GET_STATUS]) == 0 ) { 
        sendJSONOkMessage(currentUnits);
        return;

    } else if ( strcmp(command, commandStrings[COMMAND_SWITCH_MODE]) == 0 ) {
        updateDebugModeOverride(!returnDebugModeOverride());
        updateDebugMode(!returnDebugMode());
        snprintf(JSONBuffer, sizeof(JSONBuffer), "{\"Status\": \"ok\",\"Current Mode\": \"%s\"}\n", getCurrentMode()); // The current mode needs to toggle, fix this
        sendSerialFunc(JSONBuffer);

    } else if ( (strncmp(command, commandStrings[COMMAND_SET_STEP_COUNT], strlen(commandStrings[COMMAND_SET_STEP_COUNT])) == 0) ) {
        const char* numberStr = command + strlen(commandStrings[COMMAND_SET_STEP_COUNT]);
        char* endPtr;
        long value = strtol(numberStr, &endPtr, 10);

        if ( endPtr == numberStr || value < 0 ) {
            sendJSONErrorMessage("Invalid step value.");
        } else {
            updateStepHigh(true);
            updateStepsTaken(value);
            snprintf(JSONBuffer, sizeof(JSONBuffer),
             "{\"Status\": \"ok\",\"New Step Count\": %lu}\n", returnStepsTaken());
             sendSerialFunc(JSONBuffer);
        }
    } else if ( strcmp(command, commandStrings[COMMAND_GET_COMMANDS]) == 0 ) {
        snprintf(JSONBuffer, sizeof(JSONBuffer),
        "{\n\"Status\": \"ok\",\"Message\": \"Please use one of the following commands\",\n\"Commands\": ");

        for (size_t i = 0; i < sizeof(commandStrings) / sizeof(commandStrings[0]); i++) {
            const char *cmd = commandStrings[i];

            if ( strcmp(cmd, commandStrings[COMMAND_PREFIX]) == 0 ) {
                continue;
            }

            // strlen(JSONBuffer) gives the current length of the string already in JSONBuffer
            // JSONBuffer + strlen(JSONBuffer) will append to the end of the current string instead of overwriting it
            // sizeof(JSONBuffer) - strlen(JSONBuffer) is how much space is left in the buffer
            snprintf(JSONBuffer + strlen(JSONBuffer), sizeof(JSONBuffer) - strlen(JSONBuffer), "  \"");

            if ( strcmp(cmd, commandStrings[COMMAND_SET_GOAL]) == 0 || strcmp(cmd, commandStrings[COMMAND_SET_STEP_COUNT]) == 0 ) {
                snprintf(JSONBuffer + strlen(JSONBuffer), sizeof(JSONBuffer) - strlen(JSONBuffer), "%s {x}\"", cmd);
            } else {
                snprintf(JSONBuffer + strlen(JSONBuffer), sizeof(JSONBuffer) - strlen(JSONBuffer), "%s\"", cmd);
            }
        }

        snprintf(JSONBuffer + strlen(JSONBuffer), sizeof(JSONBuffer) - strlen(JSONBuffer), "\n}");
        sendSerialFunc(JSONBuffer);

    } else {
        sendJSONErrorMessage("Unknown command");
        return;
    }
}
