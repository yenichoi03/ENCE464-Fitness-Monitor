/*******************************************
 * settings.h
 *
 * Holds general settings for the step counter
 * application
 *
 * Author: Yeni Choi, Seamus Tanner, Shenal Herath
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef STEP_COUNTER_MAIN_H_
#define STEP_COUNTER_MAIN_H_

/*******************************************
 *      System Tick Rate
 *******************************************/

#define RATE_SYSTICK_HZ            1000

/*******************************************
 *      Serial Plotting
 *******************************************/

#define SERIAL_PLOTTING_ENABLED 0 // 1 = enable, 0 = disable

/*******************************************
 *      Step settings
 *******************************************/

#define STEP_GOAL_ROUNDING      100
#define STEP_THRESHOLD_HIGH     270
#define STEP_THRESHOLD_LOW      235
#define TARGET_DISTANCE_DEFAULT 1000

#define DEBUG_STEP_INCREMENT    100
#define DEBUG_STEP_DECREMENT    500
#define COMMAND_BUFFER_SIZE     128

#define KM_TO_MILES     62 / 100   // Multiply by 0.6215 to convert
#define M_PER_STEP 9/10 
#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading


/*******************************************
 *      Task Frequencies
 *******************************************/

#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_HZ 5
#define RATE_SERIAL_MESSAGE_HZ 10
#define RATE_SERIAL_PLOT_HZ 100

#define RATE_IO_PERIOD             RATE_SYSTICK_HZ / RATE_IO_HZ
#define RATE_ACCL_PERIOD           RATE_SYSTICK_HZ / RATE_ACCL_HZ
#define RATE_DISPLAY_PERIOD        RATE_SYSTICK_HZ / RATE_DISPLAY_HZ
#define RATE_SERIAL_MESSAGE_PERIOD RATE_SYSTICK_HZ / RATE_SERIAL_MESSAGE_HZ
#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_PERIOD RATE_SYSTICK_HZ / RATE_SERIAL_PLOT_HZ
#endif  // SERIAL_PLOTTING_ENABLED


/*******************************************
 *      Task Memory Allocation
 *******************************************/

// Task Stack Sizes (Size in 4-byte words)
#define IO_TASK_STACK_SIZE               150  // 150 words = 600 bytes
#define ACCL_TASK_STACK_SIZE             128  // 128 words = 512 bytes
#define DISPLAY_TASK_STACK_SIZE          175  // 175 words = 700 bytes
#define STEP_COUNT_TASK_STACK_SIZE       128  // 128 words = 512 bytes
#define SERIAL_DEBUGGING_TASK_STACK_SIZE 150  // 150 words = 600 bytes
#define SERIAL_MESSAGE_STACK_SIZE        175  // 300 words = 1200 bytes

/*******************************************
 *      Accelerometer Step Queue
 *******************************************/

#define ACCL_QUE_LENGTH 20



#endif /* STEP_COUNTER_MAIN_H_ */
