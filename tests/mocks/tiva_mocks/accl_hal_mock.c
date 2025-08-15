#include "accl_hal_mock.h"

DEFINE_FAKE_VOID_FUNC(acclHalInit);
DEFINE_FAKE_VOID_FUNC(acclHalRead, int16_t *);