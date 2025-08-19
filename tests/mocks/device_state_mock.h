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
    FUNC(updateStepsTaken)

DECLARE_FAKE_VOID_FUNC(updateDisplayMode, displayMode_t);
DECLARE_FAKE_VOID_FUNC(updateCurrentGoal, uint32_t);
DECLARE_FAKE_VOID_FUNC(updateNewGoal, uint32_t);
DECLARE_FAKE_VOID_FUNC(updateDebugMode, bool);
DECLARE_FAKE_VOID_FUNC(updateDisplayUnits, displayUnits_t);
DECLARE_FAKE_VOID_FUNC(updateWorkoutStartTick, unsigned long);
DECLARE_FAKE_VOID_FUNC(updateFlashTicksLeft, unsigned long);
DECLARE_FAKE_VOID_FUNC(updateFlashMessage, uint8_t, char);
DECLARE_FAKE_VOID_FUNC(updateStepsTaken, uint32_t);

#endif  // DEVICE_STATE_MOCK_H