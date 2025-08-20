#ifndef STEP_COUNTER_MAIN_H_
#define STEP_COUNTER_MAIN_H_

// *******************************************************
// i2c_driver.h
//
// Includes device state management, display modes, units, 
// and constants used throughout the source code.
// ENCE464-FitnessMonitor
//
// Author: Yeni Choi, Seamus Tanner, Shenal Herath 
//
// *******************************************************


#define KM_TO_MILES     62 / 100   // Multiply by 0.6215 to convert
#define M_PER_STEP 9/10
#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading
// #define SERIAL_PLOTTING_ENABLED 1
#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_HZ 5
#define RATE_SERIAL_MESSAGE_HZ 10
#define RATE_SERIAL_PLOT_HZ 100
#define TARGET_DISTANCE_DEFAULT 1000
#define STEP_GOAL_ROUNDING 100
#define ACCL_QUE_LENGTH 20

// Task Stack Sizes (Size in 4-byte words)
#define IO_TASK_STACK_SIZE               150  // 150 words = 600 bytes
#define ACCL_TASK_STACK_SIZE             75   // 75 words = 300 bytes
#define DISPLAY_TASK_STACK_SIZE          175  // 175 words = 700 bytes
#define STEP_COUNT_TASK_STACK_SIZE       100  // 100 words = 400 bytes
#define SERIAL_DEBUGGING_TASK_STACK_SIZE 150  // 150 words = 600 bytes
#define SERIAL_MESSAGE_STACK_SIZE        175  // 300 words = 1200 bytes


#endif /* STEP_COUNTER_MAIN_H_ */
