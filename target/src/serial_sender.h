/*******************************************
 * serial_sender.h
 *
 * Handles processing commands and sending data
 * over serial back to the host
 *
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef SERIAL_SENDER_H_
#define SERIAL_SENDER_H_

#include <stdint.h>
#include "device_state.h"

#define MAX_SERIAL_STR_LEN 64
#define MAX_JSON_STR_LEN   512

/**
 * @brief initialises serial communication
 */
void initSerial(void);

/**
 * @brief Sends an arbitrary string over serial
 */
void sendSerial(char *pucBuffer);

/**
 * @brief Function used for testing purposes
 */
void plotSerialTestFunc(void (*func)(char *));

/**
 * @brief Function used for testing purposes
 */
void sendSerialTestFunc(void (*func)(char *));

/**
 * @brief Sends four values over serial, to be used by a plotting program
 */
void plotSerial(int16_t value1, int16_t value2, int16_t value3, int16_t value4);

/**
 * @brief Given the current display units, sends a JSON encoded status message
 */
void sendJSONOkMessage(displayUnits_t currentUnit);

/**
 * @brief Given a message, sends a JSON encoded error message
 */
void sendJSONErrorMessage(char *errorMessage);

/**
 * @brief Given a command, validates and processes it, sending appropriate responses
 */
void receiveCommands(char *command);


#endif /* SERIAL_SENDER_H_ */

