#include "fff.h"
DEFINE_FFF_GLOBALS;
#include "unity.h"
#include "display.h"
#include "tiva_mocks/OrbitOLEDInterface_mock.h"

DEFINE_FFF_GLOBALS;

#define SECONDS_ELAPSED 10


void reset_fff(void)
{
    FFF_ORBITOLED_FAKE_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setup(void)
{
    reset_fff();
    initDisplay();

}

void teardown(void)
{
    
}

void test_initDisplay_initialises_correctly(void)
{
    //Arrange

    //Act
    initDisplay();
    //Assert
    TEST_ASSERT_EQUAL(1, OLEDInitialise_fake.call_count);
}

void test_displayUpdate_calls_OLEDStringDraw(void)
{
    //Arrange
    initDeviceState();
    updateDisplayMode(DISPLAY_STEPS);
    //Act
    displayUpdate(SECONDS_ELAPSED);

    //Assert
    TEST_ASSERT_TRUE(OLEDStringDraw_fake.call_count > 0);
}

void test_displayUpdate_displays_stepmode(void)
{
    //Arrange
    TEST_IGNORE();
    initDeviceState();
    updateDisplayMode(DISPLAY_STEPS);
    //Act
    displayUpdate(SECONDS_ELAPSED);
    //Assert
    char* check = "   Time: 0:10   ";
    const char* Draw = OLEDStringDraw_fake.arg0_val;

    for (int i=0; i < 16; i++) {

        TEST_ASSERT_EQUAL(check[i], Draw[i]);
    }
}

