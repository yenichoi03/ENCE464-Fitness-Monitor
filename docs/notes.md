# Fitness Monitor Notes V1 Notes 
By Yeni Choi, Seamus Moran-Tanner, Shenal Herath.
<h2>Module Responsibilities</h2>
acc.h<br>
accl_manager.c/.h<br>
ADC_read.c/.h<br>
button_manager.c/.h<br>
buttons4.c/.h<br>
display_manager.c/.h<br>
i2c_driver.c/.h<br>
serial_sender.c/.h<br>
switches.c/.h<br>
step_counter_main.c/.h<br>

<h3>Dependencies</h3>
This will be uploaded as a PDF later.

<h2>Structure and Activities in Main</h2>
<h3>Local Prototypes</h3>

SysTickIntHandler
- Interrupt handler for the SysTick timer
- This is a countdown timer built into the core and it can trigger an interrupt at regular intervals 

initClock
- Initialises the system clock. This sets up the clock rate of the main oscillator/crystal. 
 
 initSysTick 
 - Initialises the SysTick timer.
 - This is a built-in 24-bit countdown timer. 
 - Can be used for periodic interrupts or timing delays. 

 initDisplay 
 - Initialises the OLED display on the Orbit BoosterPack.
 - Able to power up, clearing the screen, etc.

initAccl 
- Initialises the accelerometer (MPU-9150) on the Tiva TM4C123G.
- InitAccl needs to initialise the I2C peripheral (there is 4) 

<h3>Called in Main</h3>

| Funciton      | Purpose                                                    |
| --------------| -------                                                    |
| initClock()   | Sets system clock to 20 MHz                                |
| displayInit() | Initializes display hardware                               |
| btnInit()     | Sets up button handling logic                              |
| initSysTick() | Configures a 1ms system tick (1000 Hz) using SysTick       |
| acclInit()    | Initializes accelerometer                                  |
| initADC()     | Sets up ADC for potentiometer reading                      |
| SerialInit()  | (optional) Initializes USB serial (if plotting is enabled) |


The `main()` function relies on periodic polling using the `ticksElapsed` global counter, updated every 1 ms in the `SysTickIntHandler()` interrupt.

### 1. **IO Polling (Buttons & Potentiometer)**
- **Every ~13.3 ms**
- Triggers:
  - `btnUpdateState()`
  - `pollADC()` → sets `deviceState.newGoal`
  - Goal is rounded and clamped to avoid 0.

### 2. **Accelerometer Sampling**
- **Every 5 ms**
- Captures accelerometer data using `acclGet()`.
- Calculates magnitude `sqrt(x² + y² + z²)`:
  - Step is detected when value crosses `STEP_THRESHOLD_HIGH` (270).
  - Resets when it falls below `STEP_THRESHOLD_LOW` (235).
- On first step: stores `workoutStartTick`.
- On goal match: triggers `flashMessage("Goal reached!")`.

### 3. **Display Updates**
- **Every 200 ms**
- Updates screen via `displayUpdate()`.
- Decrements flash message countdown `flashTicksLeft`.

### 4. **Serial Plotting** *(Optional)*
- **Every 10 ms**
- Sends step count and acceleration data via `SerialPlot()`.

---

### Utility Functions

- **`readCurrentTick()`**
  - Safely reads `ticksElapsed` with interrupts disabled briefly.

- **`flashMessage(char*)`**
  - Sets message to show on display.
  - Duration: `FLASH_MESSAGE_TIME * RATE_DISPLAY_UPDATE_HZ` ticks.

---


<h3>Core Logic</h3>

1. newGoal (uint32_t) - The user sets the step goal in 100 step increments. The tracker prevents a step goal of zero. The default goal is 100.  
2. stepsTaken (uint32_t) - This is incremented when the combined magnitude of the accelerometer values is greater than STEP_THRESHOLD_HIGH and stepHigh is false (which indicates that the user is sstanding still or they haven't taken a step yet).
If stepsTake == 0, a workout clock timer begins.
3. 

<h3>Input Processing</h3>
<h3>Output Generation</h3>
<h3>Timing</h3>

| Constant Name          | Frequency (Hz)| Interval (ms) | Purpose |
| ---------------------- | :-----------: | :-----------: | ------- |
| RATE_SYSTICK_HZ        | 1000          | 1             | Base system tick timer |
| RATE_IO_HZ             | 75            | ~13.3         | Polls the buttons and potentiometer |
| RATE_ACCL_HZ           | 200           | 5             | Read and process the the accelerometer |
| RATE_DISPLAY_UPDATE_HZ | 5             | 200           | Writes and updates the display |
| FLASH_MESSAGE_TIME     | 3/2           | 1.5 sec       | Flash a message onto the screen, overriding everything else |
| RATE_SERIAL_PLOT_HZ    | 100           | 10            | Applies only if serial is enabled |



initClock() sets the clock rate to 20MHz 
initSysTick sets the period of the Systick timer. SysTickPeriodSet(SysCtlClockGet() / RATE_SYSTICK_HZ) -> this creates (20MHz / 1000) = 1ms intervals 


<h3>Misc</h3>
readCurrentTick: Read the current systick value, without mangling the data. This looks like the time. 
flashMessage: Flash a message onto the screen, overriding everything else


# Queries
1. What is STEP_THRESHOLD_HIGH and STEP_THRESHOLD_LOW? I'm guessing STEP_THRESHOLD_HIGH is the threshold where the combined magnitude of the accelerometer (x, y, z) directions represents a step. 

# List of Issues to Fix 
1. Fix naming conventions to be more descriptive and consistent  
2. 