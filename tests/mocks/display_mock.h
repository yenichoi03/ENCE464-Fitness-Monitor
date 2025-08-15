#include "fff.h"
#include "display.h"



#define FFF_DISPLAY_FAKE_LIST(FUNC) \
    FUNC(initDisplay) \
    FUNC(displayUpdate) 


DECLARE_FAKE_VOID_FUNC(initDisplay);
DECLARE_FAKE_VOID_FUNC(displayUpdate, uint16_t);
