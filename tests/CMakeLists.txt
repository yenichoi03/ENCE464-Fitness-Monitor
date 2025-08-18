cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

include(CTest)
enable_testing()

add_subdirectory(unity)

add_compile_definitions(UNIT_TEST)

set(SRC_DIR ../target/src)
set(MOCKS_DIR mocks)
set(TIVAWARE_DIR ../target/libs/tivaware)
set(ORBIT_OLED_DIR ../target/libs/)

add_unity_test(test_example examples/test_example.c)

# test double example
set(TEST_DOUBLES_DIR examples/test_doubles)
add_unity_test(test_doubles_example 
    ${TEST_DOUBLES_DIR}/test_unit.c 
    ${TEST_DOUBLES_DIR}/unit.c 
    ${TEST_DOUBLES_DIR}/dependency_mock.c)
target_include_directories(test_doubles_example PRIVATE ${TEST_DOUBLES_DIR})

# circular buffer test example
set(CIRCULAR_BUFFER_DIR examples/circular_buffer)
add_unity_test(test_circular_buffer 
    ${CIRCULAR_BUFFER_DIR}/test_circular_buffer.c 
    ${CIRCULAR_BUFFER_DIR}/circBufT.c)
target_include_directories(test_circular_buffer PRIVATE ${CIRCULAR_BUFFER_DIR})

# stack test example
set(STACK_DIR examples/stack)
add_unity_test(test_stack 
    ${STACK_DIR}/test_stack.c 
    ${STACK_DIR}/stack.c) 
target_include_directories(test_stack PRIVATE ${STACK_DIR})

# Average module (uncomment below when using)
add_unity_test(test_average 
   test_average.c 
   ${SRC_DIR}/average.c)
target_include_directories(test_average PRIVATE ${SRC_DIR})

# ADC_read module (uncomment below when using)
add_unity_test(test_adc_read 
    test_adc_read.c
    ${SRC_DIR}/ADC_read.c
    ${SRC_DIR}/adc_hal_tiva.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/average_mock.c)
target_include_directories(test_adc_read PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})

add_unity_test(test_display
    test_display.c
    ${SRC_DIR}/display.c
    ${SRC_DIR}/display_hal_orbit.c
    ${SRC_DIR}/device_state.c
    ${TIVAWARE_DIR}/utils/ustdlib.c
    ${MOCKS_DIR}/tiva_mocks/OrbitOLEDInterface_mock.c)
target_include_directories(test_display PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR} ${ORBIT_OLED_DIR})

# Acceleromter read module
add_unity_test(test_accl_read
    test_accl_read.c
    ${SRC_DIR}/accl_read.c
    ${MOCKS_DIR}/tiva_mocks/accl_hal_mock.c
    ${MOCKS_DIR}/average_mock.c)
target_include_directories(test_accl_read PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})

# ADC_hal module 
add_unity_test(test_adc_hal 
    test_adc_hal.c
    ${SRC_DIR}/adc_hal_tiva.c
    ${SRC_DIR}/ADC_read.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/average_mock.c)
target_include_directories(test_adc_hal PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})

# UART_serial module 
add_unity_test(test_serial_sender 
    test_serial_sender.c
    ${SRC_DIR}/UART_serial_plotter.c
    ${SRC_DIR}/serial_hal_uart.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/tiva_mocks/uart_mock.c
    ${MOCKS_DIR}/tiva_mocks/gpio_mock.c
    ${TIVAWARE_DIR}/utils/ustdlib.c)
target_include_directories(test_serial_sender PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})


