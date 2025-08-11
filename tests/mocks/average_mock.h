#include "fff.h"
#include "average.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_AVERAGE_FAKES_LIST(FUNC) \
    FUNC(initRunningAverage)               \
    FUNC(runningAverageAdd)          \
    FUNC(getRunningAverage)                \
    FUNC(freeRunningAverage)      

DECLARE_FAKE_VALUE_FUNC(runningAverage_t*, initRunningAverage, uint8_t);
DECLARE_FAKE_VOID_FUNC(runningAverageAdd, runningAverage_t*, int16_t);
DECLARE_FAKE_VALUE_FUNC(int16_t, getRunningAverage, runningAverage_t*);
DECLARE_FAKE_VOID_FUNC(freeRunningAverage, runningAverage_t**);

