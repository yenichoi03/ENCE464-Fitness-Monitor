/*******************************************
 * clock_hal_tiva.c
 *
 * The abstraction layer for the system clock implementation
 * provides the hardware implementation of the clock init function 
 * accociated with hte tiva. 
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"


void clockHalInit(void)
{
    SysCtlClockSet (SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
        SYSCTL_XTAL_16MHZ);
}