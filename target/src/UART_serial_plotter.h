#ifndef UART_SERIAL_PLOTTER_H_
#define UART_SERIAL_PLOTTER_H_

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

#define MAX_SERIAL_STR_LEN 16

// Initialises and configures the GPIO pins for serial communication 
void initSerial(void); 

// Send an arbitrary string over serial
void sendSerial(char *pucBuffer); 

// Send four values over serial, to be used by a plotter program
void plotSerial(int16_t value1, int16_t value2, int16_t value3, int16_t value4); 

#endif /* UART_SERIAL_PLOTTER_H_ */

