add_tiva_executable(fitness-tracker
    ADC_read.c
    adc_hal_tiva.c
    buttons4.c
    display.c
    display_hal_orbit.c
    clock_hal_tiva.c
    i2c_driver.c
    UART_serial_plotter.c
    serial_hal_uart.c
    step_count.c
    main.c
    switches.c
    average.c
    device_state.c
    accl_hal_tiva.c
    accl_read.c
    user_input.c
    user_input_hal_tiva.c

)
target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
