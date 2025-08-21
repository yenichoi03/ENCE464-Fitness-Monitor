/*******************************************
 * step_count.c
 *
 * Handles the step counting logic for the
 * fitness tracker
 *
 * Author: Group20
 * Date: 8/21/2025
 *
 ******************************************/

#ifndef STEP_COUNT_H_
#define STEP_COUNT_H_


/**
 * @brief Takes in an accelerometer reading and updates the step counter if there is a detected step.
 */
void stepCountUpdate(int16_t* acc);


/**
 * @brief Checks to see if an initial step has been taken or not. If there is no initial step taken, then the timer will not begin
 */
void checkInitialStep(void);
#endif /*STEP_COUNT_H_*/