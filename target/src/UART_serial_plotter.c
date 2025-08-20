/*
 * serial_sender.c
 *
 * Sends comma-separated values over serial to a plotter
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *
 *  FitnessThur9-1
 */


#include <stdint.h>
#include <stdio.h>

#include "UART_serial_plotter.h"
#include "serial_hal_uart.h"

void initSerial(void)
{
    initSerialHal();
}

//--Circular Buffer
static char sendStr[MAX_SERIAL_STR_LEN + 1];

// Send a string over serial
void sendSerial(char *pucBuffer)
{
    // Loop while there are more characters to send.
    while(*pucBuffer)
    {
        // Write the next character to the UART Tx FIFO.
        // UARTCharPut(UART_USB_BASE, *pucBuffer);
        sendChar(pucBuffer);
        pucBuffer++;
    }
}

static void (*sendSerialFunc)(char *) = sendSerial;  // Function pointer for sendSerial behavior (used for tests)

void plotSerialTestFunc(void (*func)(char *))
{
    sendSerialFunc = func;
}

// Plot four values over serial
void plotSerial(int16_t value1, int16_t value2, int16_t value3, int16_t value4)
{
    // usprintf(sendStr, "%d, %d, %d, %d\n", (int16_t)value1, (int16_t)value2, (int16_t)value3, (int16_t)value4);
    snprintf(sendStr, sizeof(sendStr), "%d, %d, %d, %d\n", value1, value2, value3, value4);
    sendSerialFunc(sendStr);
}

