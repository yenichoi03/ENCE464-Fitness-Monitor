#ifndef DISPLAY_HAL_H
#define DISPLAY_HAL_H

#include <stdint.h>

typedef enum {
    ALIGN_LEFT = 0,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;


int displayHalInit(void);

void displayLine(char* inStr, uint8_t row, textAlignment_t alignment);

void displayHalFlashMessage(char* flashMessage);

#endif /*DISPLAY_HAL_H`*/