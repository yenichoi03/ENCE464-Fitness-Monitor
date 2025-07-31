# Fitness Monitor Notes V1 Notes 
By Yeni Choi, Seamus Moran-Tanner, Shenal Herath.
## 1.0 Module Responsibilities

| Module              | Purpose                                                    |
|-------------------- |------------------------------------------------------------|
| `acc`               | ADXL345 Accelerometer support functions                    |
| `accl_manager`      | Manages accelerometer data collection                      |
| `button_manager`    | Debounces and manages button press logic                   |
| `buttons4`          | Support for the 4 specific buttons on the Tiva/Orbit       |
| `display_manager`   | Manages the device's screen output, given its current state|
| `i2c_driver`        | I2C helper functions on Tiva Board                         |
| `serial_sender`     | Sends CSV over serial t oa plotter                         |
| `switches`          | Handles hardware switch inputs                             |
| `step_counter_main` | Main application logic and state tracking                  |

### 1.1 Dependencies
This is found in docs -> fitness-monitor-v1 -> module-dependency-diagram.jpeg

<br>

## 2.0 Macros & Global Variables

Non-timing marcros and definitions are presented here. The timing macros can be found in section 5.0.

| Macro                     | Value      | Description|
|-------------------------- |:----------:|------------|
| `STEP_GOAL_ROUNDING`      | 100        |Rounds the goal of the step by 100s|
| `STEP_THRESHOLD_HIGH`     | 270        |The highest threshold where the combined magnitude of the accelerometer (x,y,z) directions represents a step. |
| `STEP_THRESHOLD_LOW`      | 235        |The lowest threshold where the combined magnitude of the accelerometer (x,y,z) directions represents a step. |
| `TARGET_DISTANCE_DEFAULT` | 1000       |The set goal distance in km|
| `POT_SCALE_COEFF`         | 20000/4095 |In steps, adjusting to account for the potentiometer's maximum possible reading|

| Global Variables    | Datatype          | Value | Description                                                               |
|---------------------|------------------ |:-----:|---------------------------------------------------------------------------|
| `ticksElapsed`      | unsigned long     |0      |Incremented once every system tick. Must be read with `SysTickIntHandler()`|
| `deviceState`       | deviceStateInfo_t |-      |Tracks display mode, step count, workout timing, flash message status, debug flags, step goal and new goal|

<br>

## 3.0 Local Prototypes

| Function                 | Description                                                                                           |
|--------------------------|-------------------------------------------------------------------------------------------------------|
| `SysTickIntHandler()`    | - Interrupt handler for the SysTick timer<br>- Triggers at regular intervals using a countdown timer  |
| `initClock()`            | - Initialises the system clock<br>- Configures the main oscillator/crystal frequency                  |
| `initSysTick()`          | - Initialises the 24-bit built-in SysTick countdown timer<br>- Used for periodic interrupts or delays |
| `initDisplay()`          | - Initialises the OLED display (Orbit BoosterPack)<br>- Powers up and clears the screen               |
| `initAccl()`             | - Initialises the accelerometer on Tiva board<br>- Sets up the I2C peripheral                         |
| `vector3_t getAcclData()`| - Returns a struct containing (x,y,z) acceleration data                                               |


<br>

## 4.0 Timing 

| Constant Name            | Frequency (Hz)| Interval (ms) | Purpose                                                     |
| ------------------------ | :-----------: | :-----------: | ----------------------------------------------------------- |
| `RATE_SYSTICK_HZ`        | 1000          | 1             | Base system tick timer                                      |
| `RATE_IO_HZ`             | 75            | ~13.3         | Polls the buttons and potentiometer                         |
| `RATE_ACCL_HZ`           | 200           | 5             | Read and process the the accelerometer                      |
| `RATE_DISPLAY_UPDATE_HZ` | 5             | 200           | Writes and updates the display                              |
| `FLASH_MESSAGE_TIME`     | 3/2           | 1.5 sec       | Flash a message onto the screen, overriding everything else |
| `RATE_SERIAL_PLOT_HZ`    | 100           | 10            | Plots the mean acceleromter (x,y,z) values over USB serial (applies only if serial is enabled) |

<br>

## 5.0 Activities in Main

| Funciton        | Purpose                                                    |
| --------------- | ---------------------------------------------------------- |
| `initClock()`   | Sets system clock to 20MHz                                 |
| `displayInit()` | Initialises display hardware                               |
| `btnInit()`     | Sets up button handling logic                              |
| `initSysTick()` | Configures a 1ms system tick (1000Hz) using SysTick        |
| `acclInit()`    | Initialises accelerometer                                  |
| `initADC()`     | Sets up ADC for potentiometer reading                      |
| `SerialInit()`  | Initialises USB serial (if plotting is enabled)            |

### 5.1 Task Execution 
The `main()` function relies on periodic polling using the `ticksElapsed` counter, updated every 1ms in the `SysTickIntHandler()` interrupt.

**IO Polling (Buttons & Potentiometer)**
- **Every ~13.3 ms**
- Triggers:
  - `btnUpdateState()`
  - `pollADC()` 
  - Sets `deviceState.newGoal`
  - Goal is rounded and clamped to avoid 0

**Accelerometer Reading**
- **Every 5 ms**
- Gets the accelerometer data using `acclGet()`
- Calculates magnitude `sqrt(x^2 + y^2 + z^2)`:
  - Step is detected when value crosses `STEP_THRESHOLD_HIGH` (270)
  - Resets when it falls below `STEP_THRESHOLD_LOW` (235)
- On first step, this stores `workoutStartTick`
- When goal met, this triggers `flashMessage("Goal reached!")`

**Display Updates**
- **Every 200 ms**
- Updates screen with time of workout `displayUpdate()`
- Decrements flash message countdown `flashTicksLeft`

**Serial Plotting (optional)** 
- **Every 10 ms**
- Sends step count and mean acceleration data via `SerialPlot()`

### 5.2 Helper Functions

| Function              | Duration                                            | Description                                  |
|-----------------------|-----------------------------------------------------|----------------------------------------------|
| `readCurrentTick()`   | -                                                   |Reads `ticksElapsed` while interrupts disabled|
| `flashMessage(char*)` | `FLASH_MESSAGE_TIME * RATE_DISPLAY_UPDATE_HZ` ticks |Flash a message to the screen, overriding everything else  |
