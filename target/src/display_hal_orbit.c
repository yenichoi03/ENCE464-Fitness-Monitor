/*******************************************
 * <file>
 *
 * <description>
 * 
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 * 
 ******************************************/

#include <stdint.h>
#include "display_hal.h"
#include "OrbitOLED/OrbitOLEDInterface.h"

#define ORBIT_DISPLAY_WIDTH 16

int displayHalInit(void)
{
    OLEDInitialise();
    return ORBIT_DISPLAY_WIDTH;
}

void displayLine(char* inStr, uint8_t row, textAlignment_t alignment)
{
    // Get the length of the string, but prevent it from being more than 16 chars long
    uint8_t inStrLength = 0;
    while (inStr[inStrLength] != '\0' && inStrLength < ORBIT_DISPLAY_WIDTH) {
        inStrLength++;
    }

    // Create a 16-char long array to write to
    uint8_t i = 0;
    char toDraw[ORBIT_DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    for (i = 0; i < ORBIT_DISPLAY_WIDTH; i++) {
        toDraw[i] = ' ';
    }
    toDraw[ORBIT_DISPLAY_WIDTH] = '\0'; // Set the last character to EOF

    // Set the starting position based on the alignment specified
    uint8_t startPos = 0;
    switch (alignment) {
    case ALIGN_LEFT:
        startPos = 0;
        break;
    case ALIGN_CENTRE:
        startPos = (ORBIT_DISPLAY_WIDTH - inStrLength) /  2;
        break;
    case ALIGN_RIGHT:
        startPos = (ORBIT_DISPLAY_WIDTH - inStrLength);
        break;
    }

    // Copy the string we were given onto the 16-char row
    for (i = 0; i < inStrLength; i++) {
        toDraw[i + startPos] = inStr[i];
    }

    OLEDStringDraw (toDraw, 0, row);
}


void displayHalFlashMessage(char* flashMessage) 
{
    char* emptyLine = "                ";
    OLEDStringDraw (emptyLine, 0, 0);
    displayLine(flashMessage, 1, ALIGN_CENTRE);
    OLEDStringDraw (emptyLine, 0, 2);
    OLEDStringDraw (emptyLine, 0, 3);
}