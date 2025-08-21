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

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "driverlib/debug.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/uart.h"
#include "inc/hw_memmap.h"

#include "serial_hal.h"

//---USB Serial comms: UART0, Rx:PA0 , Tx:PA1
#define BAUD_RATE            9600
#define UART_USB_BASE        UART0_BASE
#define UART_USB_PERIPH_UART SYSCTL_PERIPH_UART0
#define UART_USB_PERIPH_GPIO SYSCTL_PERIPH_GPIOA
#define UART_USB_GPIO_BASE   GPIO_PORTA_BASE
#define UART_USB_GPIO_PIN_RX GPIO_PIN_0
#define UART_USB_GPIO_PIN_TX GPIO_PIN_1
#define UART_USB_GPIO_PINS   UART_USB_GPIO_PIN_RX | UART_USB_GPIO_PIN_TX

void initSerialHal(void)
{
    //
    // Enable GPIO port A which is used for UART0 pins.
    //
    SysCtlPeripheralEnable(UART_USB_PERIPH_UART);
    SysCtlPeripheralEnable(UART_USB_PERIPH_GPIO);
    //
    // Select the alternate (UART) function for these pins.
    //
    GPIOPinTypeUART(UART_USB_GPIO_BASE, UART_USB_GPIO_PINS);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);

    UARTConfigSetExpClk(UART_USB_BASE, SysCtlClockGet(), BAUD_RATE,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);

    UARTFIFOEnable(UART_USB_BASE);
    UARTEnable(UART_USB_BASE);
}

void sendChar(char *pucBuffer)
{
    UARTCharPut(UART_USB_BASE, *pucBuffer);
}

// bool serialCharactersAvailable(void)
// {
//     return UARTCharsAvail(UART_USB_BASE);
// }

uint32_t readChar(void)
{
    return UARTCharGetNonBlocking(UART_USB_BASE);
}