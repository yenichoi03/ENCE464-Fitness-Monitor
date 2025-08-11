#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(runningAverage_t*, initRunningAverage, uint8_t);
DEFINE_FAKE_VOID_FUNC(runningAverageAdd, runningAverage_t*, int16_t);
DEFINE_FAKE_VALUE_FUNC(int16_t, getRunningAverage, runningAverage_t*);
DEFINE_FAKE_VOID_FUNC(freeRunningAverage, runningAverage_t**);
