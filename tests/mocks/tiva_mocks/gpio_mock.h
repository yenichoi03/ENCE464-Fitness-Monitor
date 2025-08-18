#include "fff.h"

#include <stdbool.h>
#include <stdint.h>

#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "inc/hw_memmap.h"

#define FFF_GPIO_FAKES_LIST(FUNC) \
    FUNC(GPIOPinTypeUART)         \
    FUNC(GPIOPinConfigure)

DECLARE_FAKE_VOID_FUNC(GPIOPinTypeUART, uint32_t, uint8_t);
DECLARE_FAKE_VOID_FUNC(GPIOPinConfigure, uint32_t);
