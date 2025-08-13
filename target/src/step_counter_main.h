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

#define MAX_STR_LEN 16
#define M_PER_STEP 9/10

#define SERIAL_PLOTTING_ENABLED 1
#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_HZ 5
#define RATE_SERIAL_PLOT_HZ 100


void flashMessage(char* toShow);

#endif /* STEP_COUNTER_MAIN_H_ */
