#include "device_state_mock.h"

DEFINE_FAKE_VOID_FUNC(updateDisplayMode, displayMode_t);
DEFINE_FAKE_VOID_FUNC(updateCurrentGoal, uint32_t);
DEFINE_FAKE_VOID_FUNC(updateNewGoal, uint32_t);
DEFINE_FAKE_VOID_FUNC(updateDebugMode, bool);
DEFINE_FAKE_VOID_FUNC(updateDisplayUnits, displayUnits_t);
DEFINE_FAKE_VOID_FUNC(updateWorkoutStartTick, unsigned long);
DEFINE_FAKE_VOID_FUNC(updateFlashTicksLeft, unsigned long);
DEFINE_FAKE_VOID_FUNC(updateFlashMessage, uint8_t, char);
DEFINE_FAKE_VOID_FUNC(updateStepsTaken, uint32_t);