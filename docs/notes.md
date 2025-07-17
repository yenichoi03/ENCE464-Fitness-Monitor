<h1>Fitness Monitor Notes</h1>
Structure and Activities in Main
-
SysTickIntHandler
- 
initClock: Sets the clock rate 
readCurrentTick: Read the current systick value, without mangling the data. This looks like the time. 
flashMessage: Flash a message onto the screen, overriding everything else

Input Processing:
Output Generation:
State & Mode Transitions: 
1. newGoal (uint32_t) - The user sets the step goal in 100 step increments. The tracker prevents a step goal of zero. The default goal is 100.  
2. stepsTaken (uint32_t) - This is incremented when the combined magnitude of the accelerometer values is greater than STEP_THRESHOLD_HIGH and stepHigh is false (which indicates that the user is sstanding still or they haven't taken a step yet).
If stepsTake == 0, a workout clock timer begins.
3. 

Queries
-
1. What is STEP_THRESHOLD_HIGH and STEP_THRESHOLD_LOW? I'm guessing STEP_THRESHOLD_HIGH is the threshold where the combined magnitude of the accelerometer (x, y, z) directions represents a step. 

List of Issues to Fix 
1. Fix naming conventions to be more descriptive and consistent  
2. Combine