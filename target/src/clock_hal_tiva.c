
#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"

void clockHalInit(void)
{
    SysCtlClockSet (SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
        SYSCTL_XTAL_16MHZ);
}