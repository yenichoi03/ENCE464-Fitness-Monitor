#ifndef ACCL_MOCK_H
#define ACCL_MOCK_H

#include <stdint.h>

#include "accl_hal.h"

#include "fff.h"

#define FFF_ACCL_HAL_FAKES_LIST(FUNC) \
    FUNC(acclHalInit)                 \
    FUNC(acclHalRead)

DECLARE_FAKE_VOID_FUNC(acclHalInit);
DECLARE_FAKE_VOID_FUNC(acclHalRead, int16_t *);

#endif