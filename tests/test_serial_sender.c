#include "unity.h"
#include <stdint.h>
#include <string.h>


#include "driverlib/pin_map.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "device_state_mock.h"
#include "tiva_mocks/gpio_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/uart_mock.h"

#include "serial_hal.h"
#include "serial_sender.h"

#define UART_USB_GPIO_PINS      GPIO_PIN_0 | GPIO_PIN_1

/* Static variables */
static char testBuffer[MAX_JSON_STR_LEN + 1];
static int callCount = 0;


/* Helper functions */      
void reset_fff(void)
{
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_UART_FAKES_LIST(RESET_FAKE);
    FFF_GPIO_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

// This gets the arguments without sending to UART 
void sendSerialTest(char *str)
{
    strncpy(testBuffer, str, sizeof(testBuffer));
    callCount++;
}

/* Unity setup and teardown */
void setUp(void)
{
    reset_fff();
    plotSerialTestFunc(sendSerialTest);
    sendSerialTestFunc(sendSerialTest);
    memset(testBuffer, '\0', sizeof(testBuffer));
    callCount = 0;
    initDeviceState();
}

void tearDown(void)
{
    
}

void test_initSerialHal_calls_peripheral_enable(void)
{
    // Act
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(2, SysCtlPeripheralEnable_fake.call_count);
}

void test_initSerialHal_enables_GPIO_port_for_UART(void)
{
    // Act
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(SYSCTL_PERIPH_UART0, SysCtlPeripheralEnable_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(SYSCTL_PERIPH_GPIOA, SysCtlPeripheralEnable_fake.arg0_history[1]);
}

void test_initSerialHal_configures_GPIO_rx_pin(void)
{
    // Act
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(GPIO_PA0_U0RX, GPIOPinConfigure_fake.arg0_history[0]);

}

void test_initSerialHal_configures_GPIO_tx_pin(void)
{
    // Act
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(GPIO_PA1_U0TX, GPIOPinConfigure_fake.arg0_history[1]);

}

void test_initSerialHal_configures_GPIO_base_and_pins()
{
    // Act 
    initSerialHal();

    //Assert 
    TEST_ASSERT_EQUAL(1, GPIOPinTypeUART_fake.call_count);
    TEST_ASSERT_EQUAL(GPIO_PORTA_BASE, GPIOPinTypeUART_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(UART_USB_GPIO_PINS, GPIOPinTypeUART_fake.arg1_history[0]);
}

void test_initSerialHal_configures_SetExpClk(void)
{
    // Act 
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(1, UARTConfigSetExpClk_fake.call_count);
    TEST_ASSERT_EQUAL(UART0_BASE, UARTConfigSetExpClk_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(SysCtlClockGet(), UARTConfigSetExpClk_fake.arg1_history[0]);
    TEST_ASSERT_EQUAL(9600, UARTConfigSetExpClk_fake.arg2_history[0]);
    TEST_ASSERT_EQUAL(UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE, UARTConfigSetExpClk_fake.arg3_history[0]);

}

void test_initSerialHal_configures_UARTFIFOEnable_with_UART_base(void)
{
    // Act 
    initSerialHal();

    // Assert
    TEST_ASSERT_EQUAL(1, UARTFIFOEnable_fake.call_count);
    TEST_ASSERT_EQUAL(UART0_BASE, UARTFIFOEnable_fake.arg0_history[0]);
}

void test_initSerialHal_enables_UART_tx_and_rx(void)
{
    // Act
    initSerialHal();

    // Assert 
    TEST_ASSERT_EQUAL(1, UARTEnable_fake.call_count);
    TEST_ASSERT_EQUAL(UART0_BASE, UARTFIFOEnable_fake.arg0_history[0]);
}



/* Testing Serial logic */

void test_sendSerial_with_empty_string_does_not_call_UARTCharPut(void)
{
    // Act 
    char empty[] = "";
    sendSerial(empty);

    // Assert 
    TEST_ASSERT_EQUAL(0, UARTCharPut_fake.call_count);
}

void test_sendSerial_sends_each_character(void)
{
    // Arange 
    char message[] = "Test";
    
    // Act 
    sendSerial(message);

    // Assert 
    TEST_ASSERT_EQUAL(strlen(message), UARTCharPut_fake.call_count);

    for (int i = 0; i < strlen(message); i++) {
        TEST_ASSERT_EQUAL(UART0_BASE, UARTCharPut_fake.arg0_history[i]);
        TEST_ASSERT_EQUAL(message[i], UARTCharPut_fake.arg1_history[i]);
    }
}

void test_sendSerial_with_single_character_calls_UARTCharPut_once(void)
{
    // Arrange 
    char one[] = "X";
    
    // Act 
    sendSerial(one);

    // Assert 
    TEST_ASSERT_EQUAL(1, UARTCharPut_fake.call_count);
    TEST_ASSERT_EQUAL(UART0_BASE, UARTCharPut_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL('X', UARTCharPut_fake.arg1_history[0]);
}

void test_plotSerial_formats_and_sends_values_correctly(void)
{
    // Arrange
    callCount = 0;
    memset(testBuffer, 0, sizeof(testBuffer));
    plotSerialTestFunc(sendSerialTest);

    // Act
    plotSerial(1, 2, 3, 4);

    // Assert
    TEST_ASSERT_EQUAL(1, callCount);
    TEST_ASSERT_EQUAL_STRING("1, 2, 3, 4\n", testBuffer);
}

void test_plotSerial_with_max_values(void) 
{
    // Arrange 
    memset(testBuffer, 0, sizeof(testBuffer));
    plotSerialTestFunc(sendSerialTest); // use the test double

    // Act 
    plotSerial(INT16_MAX, INT16_MAX, INT16_MAX, INT16_MAX);
    
    // Assert 
    TEST_ASSERT_EQUAL_STRING("32767, 32767, 32767, 32767\n", testBuffer);
}

void test_plotSerial_with_min_values(void) 
{
    // Arrange 
    memset(testBuffer, 0, sizeof(testBuffer));
    plotSerialTestFunc(sendSerialTest); // use the test double
    
    // Act 
    plotSerial(INT16_MIN, INT16_MIN, INT16_MIN, INT16_MIN);
    
    // Assert 
    TEST_ASSERT_EQUAL_STRING("-32768, -32768, -32768, -32768\n", testBuffer);
}

// Command handling tests
void test_receive_commands_with_invalid_prefix_sends_error_message(void)
{

    // Arrange
    char command[] = "invalidCommand";

    // Act
    receiveCommands(command);

    // Assert
    TEST_ASSERT_EQUAL_STRING("{\"Status\": \"error\",\"Message\": \"Invalid prefix, please begin command with 'fm!'.\"}\n", testBuffer);
}

void test_receive_commands_with_invalid_command_sends_error_message(void)
{
    // Arrange
    char command[] = "fm!invalidCommand";

    // Act
    receiveCommands(command);

    // Assert
    TEST_ASSERT_EQUAL_STRING("{\"Status\": \"error\",\"Message\": \"Unknown command\"}\n", testBuffer);
}

// void test_receive_commands_get_sends_correct_status(void)
// {
//     // Arrange
//     char command[] = "fm!get";

//     // Act
//     receiveCommands(command);

//     // Assert
//     char expectedBuffer[] = "\n{\n\t\"Status\": \"ok\",\n\t\"Step Count\": 0,\n\t\"Step Goal\": 0,\n\t\"Percentage of Goal\": 0,\n\t\"Goal Reached\": false,\n\t\"Distance Travelled (km)\": 0,\n\t\"Step Units\": steps,\n\t\"Distance Units\": km,\n\t\"Current Screen\": Steps,\n\t\"Current Mode\": \"Operational Mode\",\n\t\"Time (ms)\": 0\n}";
//     TEST_ASSERT_EQUAL_STRING("\n{\n\t\"Status\": \"ok\",\n\t\"Step Count\": 0,\n\t\"Step Goal\": 0,\n\t\"Percentage of Goal\": 0,\n\t\"Goal Reached\": false,\n\t\"Distance Travelled (km)\": 0,\n\t\"Step Units\": steps,\n\t\"Distance Units\": km,\n\t\"Current Screen\": Steps,\n\t\"Current Mode\": \"Operational Mode\",\n\t\"Time (ms)\": 0\n}", testBuffer);
// }

void test_receive_commands_set_step_sends_correct_output(void)
{
    // Arrange
    char command1[] = "fm!setStep 5000";

    // Act
    receiveCommands(command1);

    // Assert
    char expectedStatus[] = "{\"Status\": \"ok\",\"New Step Count\": 0}\n";
    TEST_ASSERT_EQUAL_STRING(expectedStatus, testBuffer);
    TEST_ASSERT_EQUAL(5000, updateStepsTaken_fake.arg0_val);
}

void test_receive_commands_set_goal_sends_correct_output(void)
{
    // Arrange
    char command1[] = "fm!setGoal 5000";

    // Act
    receiveCommands(command1);

    // Assert
    char expectedStatus[] = "{\"Status\": \"ok\",\"New Step Goal\": 0, \"Previous Step Goal\": 0}\n";
    TEST_ASSERT_EQUAL_STRING(expectedStatus, testBuffer);
    TEST_ASSERT_EQUAL(5000, updateCurrentGoal_fake.arg0_val);
}