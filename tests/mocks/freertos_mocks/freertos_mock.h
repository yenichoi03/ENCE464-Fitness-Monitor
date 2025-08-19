#ifndef SEMPHR_MOCK_H
#define SEMPHR_MOCK_H

#include "FreeRTOS.h"
#include "semphr.h"

#undef xSemaphoreCreateMutex
#undef xSemaphoreTake
#undef xSemaphoreGive

#include "fff.h"

#define FFF_FREERTOS_FAKES_LIST(FUNC) \
    FUNC(xSemaphoreCreateMutex)       \
    FUNC(xSemaphoreTake)              \
    FUNC(xSemaphoreGive)

DECLARE_FAKE_VALUE_FUNC(SemaphoreHandle_t, xSemaphoreCreateMutex);
DECLARE_FAKE_VOID_FUNC(xSemaphoreTake, SemaphoreHandle_t, TickType_t);
DECLARE_FAKE_VOID_FUNC(xSemaphoreGive, SemaphoreHandle_t);

#endif /* SEMPHR_MOCK_H */