/*******************************************
 * serial_hal_uart.h
 *
 * Holds the implementation of the serial HAL
 * for the tiva uart interface
 *
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef SERIAL_HAL_UART_H_
#define SERIAL_HAL_UART_H_

#include <stdint.h>


// Initialises and configures the GPIO pins for serial communication
/**
 * @brief Initialises and configures the GPIO pins for serial communication over UART
 */
void initSerialHal(void);

/**
 * @brief Sends a character over serial
 */
void sendChar(char *pucBuffer);

/**
 * @brief Reads a character from the serial input, returns the character or -1 if no character is available
 */
uint32_t readChar(void);

#endif /* SERIAL_HAL_UART_H_ */