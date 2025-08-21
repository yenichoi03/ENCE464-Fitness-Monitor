/*******************************************
 * display_hal.h
 *
 * Holds the definitions for the display HAL
 *
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef DISPLAY_HAL_H
#define DISPLAY_HAL_H

#include <stdint.h>

typedef enum {
    ALIGN_LEFT = 0,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;

/**
 * @brief Initialises the display HAL
 */
int displayHalInit(void);

/**
 * @brief Given a string, row and text alignment, displays the string
 */
void displayLine(char* inStr, uint8_t row, textAlignment_t alignment);

/**
 * @brief Given a string, flashes the string to the display
 */
void displayHalFlashMessage(char* flashMessage);

#endif /*DISPLAY_HAL_H`*/