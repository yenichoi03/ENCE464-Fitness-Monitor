#include "device_state_mock.h"

DEFINE_FAKE_VOID_FUNC(initDeviceState);

DEFINE_FAKE_VOID_FUNC(updateDisplayMode, displayMode_t);
DEFINE_FAKE_VOID_FUNC(updateCurrentGoal, uint32_t);
DEFINE_FAKE_VOID_FUNC(updateNewGoal, uint32_t);
DEFINE_FAKE_VOID_FUNC(updateDebugMode, bool);
DEFINE_FAKE_VOID_FUNC(updateDebugModeOverride, bool);
DEFINE_FAKE_VOID_FUNC(updateStepHigh, bool);
DEFINE_FAKE_VOID_FUNC(updateDisplayUnits, displayUnits_t);
DEFINE_FAKE_VOID_FUNC(updateWorkoutStartTick, unsigned long);
DEFINE_FAKE_VOID_FUNC(updateFlashTicksLeft, unsigned long);
DEFINE_FAKE_VOID_FUNC(updateElapsedTimeMS, unsigned long);
DEFINE_FAKE_VOID_FUNC(updateFlashMessage, uint8_t, char);
DEFINE_FAKE_VOID_FUNC(updateStepsTaken, uint32_t);
DEFINE_FAKE_VOID_FUNC(updateDistanceTravelledMetres, uint32_t);

DEFINE_FAKE_VALUE_FUNC(uint32_t, returnStepsTaken);
DEFINE_FAKE_VALUE_FUNC(uint32_t, returnCurrentGoal);
DEFINE_FAKE_VALUE_FUNC(uint32_t, returnNewGoal);
DEFINE_FAKE_VALUE_FUNC(uint32_t, returnDistanceTravelledMetres);
DEFINE_FAKE_VALUE_FUNC(bool, returnDebugMode);
DEFINE_FAKE_VALUE_FUNC(bool, returnDebugModeOverride);
DEFINE_FAKE_VALUE_FUNC(bool, returnStepHigh);
DEFINE_FAKE_VALUE_FUNC(displayMode_t, returnDisplayMode);
DEFINE_FAKE_VALUE_FUNC(displayUnits_t, returnDisplayUnits);
DEFINE_FAKE_VALUE_FUNC(char *, returnFlashMessage);
DEFINE_FAKE_VALUE_FUNC(unsigned long, returnFlashTicksLeft);
DEFINE_FAKE_VALUE_FUNC(unsigned long, returnWorkoutStartTick);
DEFINE_FAKE_VALUE_FUNC(unsigned long, returnElapsedTimeMS);