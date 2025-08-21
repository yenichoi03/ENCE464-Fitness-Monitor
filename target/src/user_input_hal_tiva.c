 /*******************************************
 * user_input_hal.c
 *
 * Responsible for the hardware 
 * implementation for the user inputs to the tiva board. 
 * 
 * Author: Group20
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdbool.h>

#include "buttons4.h"
#include "switches.h"
#include "user_input_hal.h"



void inputHalInit(void)
{
    initButtons();
    initSwitch();
}


void inputPoll(void)
{
    updateButtons();
    updateSwitch();
}

bool inputCheckLeft(void) 
{
    return (checkButton(LEFT) == PUSHED);
}

bool inputCheckRight(void)
{
    return (checkButton(RIGHT) == PUSHED);
}

bool inputCheckUp(void)
{   
    return (checkButton(UP) == PUSHED);
}

bool inputCheckDown(void)
{
    return (checkButton(DOWN) == PUSHED);
}

bool inputCheckDebug(void)
{
    return isSwitchUp();
}

bool inputCheckDownHeld(void)
{
    return (isDown(DOWN) == true);
}