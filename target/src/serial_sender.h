#ifndef SERIAL_SENDER_H_
#define SERIAL_SENDER_H_

// *******************************************************
// serial_sender.h
//
// Provides functions for sending data over UART serial
// to a plotter. Sends comma-separated values over serial.
// ENCE464-FitnessMonitor
//
// Author: Matt Suter
//
// *******************************************************
#include <stdint.h>
#include "device_state.h"

#define MAX_SERIAL_STR_LEN 64
#define MAX_JSON_STR_LEN   512

void initSerial(void);

// Send an arbitrary string over serial
void sendSerial(char *pucBuffer); 

void plotSerialTestFunc(void (*func)(char *));
void sendSerialTestFunc(void (*func)(char *));

// Send four values over serial, to be used by a plotter program
void plotSerial(int16_t value1, int16_t value2, int16_t value3, int16_t value4); 

void sendJSONOkMessage(displayUnits_t currentUnit);

void sendJSONErrorMessage(char *errorMessage);

void receiveCommands(char *command);


#endif /* SERIAL_SENDER_H_ */

