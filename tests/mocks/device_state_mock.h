#ifndef DEVICE_STATE_MOCK_H
#define DEVICE_STATE_MOCK_H

#include "fff.h"

#include <stdbool.h>
#include <stdint.h>

#include "display.h"

#include "device_state.h"


#define FFF_DEVICE_STATE_FAKES_LIST(FUNC) \
    FUNC(updateDisplayMode)               \
    FUNC(updateCurrentGoal)               \
    FUNC(updateNewGoal)                   \
    FUNC(updateDebugMode)                 \
    FUNC(updateDisplayUnits)              \
    FUNC(updateWorkoutStartTick)          \
    FUNC(updateFlashTicksLeft)            \
    FUNC(updateFlashMessage)              \
    FUNC(updateStepsTaken)                \
    FUNC(updateDistanceTravelledMetres)   \
    FUNC(returnStepsTaken)                \
    FUNC(returnCurrentGoal)               \
    FUNC(returnNewGoal)                   \
    FUNC(returnDistanceTravelledMetres)   \
    FUNC(returnDebugMode)                 \
    FUNC(returnDisplayMode)               \
    FUNC(returnDisplayUnits)              \
    FUNC(returnFlashMessage)              \
    FUNC(returnFlashTicksLeft)            \
    FUNC(returnWorkoutStartTick)          \
    FUNC(initDeviceState)                 \
    FUNC(returnElapsedTimeMS)             \
    FUNC(updateElapsedTimeMS)             \
    FUNC(returnStepHigh)                  \
    FUNC(updateStepHigh)                  \
    FUNC(returnDebugModeOverride)         \
    FUNC(updateDebugModeOverride)


DECLARE_FAKE_VOID_FUNC(initDeviceState);

DECLARE_FAKE_VOID_FUNC(updateDisplayMode, displayMode_t);
DECLARE_FAKE_VOID_FUNC(updateCurrentGoal, uint32_t);
DECLARE_FAKE_VOID_FUNC(updateNewGoal, uint32_t);
DECLARE_FAKE_VOID_FUNC(updateDebugMode, bool);
DECLARE_FAKE_VOID_FUNC(updateDebugModeOverride, bool);
DECLARE_FAKE_VOID_FUNC(updateStepHigh, bool);
DECLARE_FAKE_VOID_FUNC(updateDisplayUnits, displayUnits_t);
DECLARE_FAKE_VOID_FUNC(updateWorkoutStartTick, unsigned long);
DECLARE_FAKE_VOID_FUNC(updateElapsedTimeMS, unsigned long);
DECLARE_FAKE_VOID_FUNC(updateFlashTicksLeft, unsigned long);
DECLARE_FAKE_VOID_FUNC(updateFlashMessage, uint8_t, char);
DECLARE_FAKE_VOID_FUNC(updateStepsTaken, uint32_t);
DECLARE_FAKE_VOID_FUNC(updateDistanceTravelledMetres, uint32_t);

DECLARE_FAKE_VALUE_FUNC(uint32_t, returnStepsTaken);
DECLARE_FAKE_VALUE_FUNC(uint32_t, returnCurrentGoal);
DECLARE_FAKE_VALUE_FUNC(uint32_t, returnNewGoal);
DECLARE_FAKE_VALUE_FUNC(uint32_t, returnDistanceTravelledMetres);
DECLARE_FAKE_VALUE_FUNC(bool, returnDebugMode);
DECLARE_FAKE_VALUE_FUNC(bool, returnDebugModeOverride);
DECLARE_FAKE_VALUE_FUNC(bool, returnStepHigh);
DECLARE_FAKE_VALUE_FUNC(displayMode_t, returnDisplayMode);
DECLARE_FAKE_VALUE_FUNC(displayUnits_t, returnDisplayUnits);
DECLARE_FAKE_VALUE_FUNC(char *, returnFlashMessage);
DECLARE_FAKE_VALUE_FUNC(unsigned long, returnFlashTicksLeft);
DECLARE_FAKE_VALUE_FUNC(unsigned long, returnWorkoutStartTick);
DECLARE_FAKE_VALUE_FUNC(unsigned long, returnElapsedTimeMS);

#endif  // DEVICE_STATE_MOCK_H