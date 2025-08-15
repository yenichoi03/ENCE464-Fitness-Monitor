#include "OrbitOLED/OrbitOLEDInterface.h"
#include "fff.h"


#define FFF_ORBITOLED_FAKE_LIST(FUNC) \
    FUNC(OLEDStringDraw) \
    FUNC(OLEDInitialise) \
    FUNC(OLEDClear)

DECLARE_FAKE_VOID_FUNC(OLEDStringDraw, const char *, uint32_t, uint32_t);

DECLARE_FAKE_VOID_FUNC(OLEDInitialise);

DECLARE_FAKE_VOID_FUNC(OLEDClear);