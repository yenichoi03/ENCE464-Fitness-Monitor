#include "OrbitOLEDInterface_mock.h"




DEFINE_FAKE_VOID_FUNC(OLEDStringDraw, const char *, uint32_t, uint32_t);

DEFINE_FAKE_VOID_FUNC(OLEDInitialise);

DEFINE_FAKE_VOID_FUNC(OLEDClear);