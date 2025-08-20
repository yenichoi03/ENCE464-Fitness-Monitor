#include "fff.h"

#include <stdbool.h>
#include <stdint.h>

#include "driverlib/uart.h"


#define FFF_UART_FAKES_LIST(FUNC)     \
    FUNC(UARTConfigSetExpClk)         \
    FUNC(UARTFIFOEnable)              \
    FUNC(UARTEnable)                  \
    FUNC(UARTCharPut)                 \
    FUNC(UARTCharGetNonBlocking)

DECLARE_FAKE_VOID_FUNC(UARTConfigSetExpClk, uint32_t, uint32_t, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTFIFOEnable, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTEnable, uint32_t);
DECLARE_FAKE_VOID_FUNC(UARTCharPut, uint32_t, uint8_t);
DECLARE_FAKE_VALUE_FUNC(int32_t, UARTCharGetNonBlocking, uint32_t);