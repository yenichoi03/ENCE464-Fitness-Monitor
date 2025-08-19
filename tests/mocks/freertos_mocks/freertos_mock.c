#include "freertos_mock.h"

DEFINE_FAKE_VALUE_FUNC(SemaphoreHandle_t, xSemaphoreCreateMutex);
DEFINE_FAKE_VOID_FUNC(xSemaphoreTake, SemaphoreHandle_t, TickType_t);
DEFINE_FAKE_VOID_FUNC(xSemaphoreGive, SemaphoreHandle_t);