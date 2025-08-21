<h1>Fitness Monitor v2.0 Specification</h1>

> **Fitness Monitor v1.0**  
> Initially developed as part of an ENCE361 project, it provided basic tracking of user workouts and steps using the TIVA Launchpad and Orbit Board.

**Fitness Monitor v2.0** builds upon this foundation and introduces several key improvements:

- **Redesigned software architecture**
- **Applied Test-Driven Development (TDD) across multiple modules**
- **Implemented a multitasking application on an RTOS**
- **Added support for a wireless command/response interface**
- **Integrated automated testing for new features** 


## Inputs
### Inputs to TIVA Launchpad & Orbit Board

| Name          | TIVA input | Description |
| ---           | ---        | ---         |
| ScrollWheel   | AIN0       | Provided by the potentiometer on the Orbit board, which produces an analogue signal on pin AIN0 |
| RESET         | n/a        | The RESET button on the TIVA board |
| UP            | GPIO E0    | Button located on Orbit board |
| DOWN          | GPIO D2    | Button located on Orbit board |
| LEFT          | GPIO F4    | Button located on TIVA board |
| RIGHT         | GPIO F0    | Button located on TIVA board |
| SW1           | GPIO A7    | Switch located on Orbit board |
| Accelerometer | I2C        | ADXL345 accelerometer located on the Orbit Board. Provides 3-axis acceleration measurements. |

### Inputs to Serial Interface 
| Command                | Description | 
| ---                    | ---         | 
| `fm!get`               | Gets all the information about the device state, including step count, distance travelled, step goal, the percentage of the goal achieved, status of whether or not the goal was achieved, step unit setting, distance unit setting, current screen name, current mode name, and time in milliseconds since last reset | 
| `fm!switchUnits`       | Switches the units of the step count and distance travelled between SI units (steps and Km) and alternative units (% and miles) | 
| `fm!switchModes`       | Switches the mode of the device between "Operational Mode" and "Test Mode" |
| `fm!setGoal {x}`       | Allows the user to set a custom step goal| 
| `fm!setStep {x}`  | Modifies the step count and distance without making any physical steps. This mode is used for debugging.|
| `fm!getCommands`       | Shows the range of commands that the Fitness Monitor supports through the serial monitor. |
| `fm!reset`             | Resets the steps count, distance travelled, time since reset, and the step goal to their default values on the Fitness Monitor. Step unit setting, distance unit setting, current screen name and current mode name are retained |
<!-- Need to confirm fm!reset command -->

## Outputs
### Outputs of TIVA Launchpad & Orbit Board

The OLED should display one of three different screens:

>**Steps** : Shows the steps counted since the last reset or power cycle
>
>**Distance** : Shows the estimated total distance travelled since the last reset or power cycle
>
>**Set Goal** : Shows a _new step goal_ value derived from the ScrollWheel input

### Outputs of Serial Interface
| Command | Output |
|---------|--------|
| `fm!get` | `{Status: x, Step Count: x, Step Goal: x, Percentage of Goal: x, Goal Reached: x, Distance Travelled: x, Step Units: x, Distance Units: x, Current Screen: x, Current Mode: x, Time (ms): x}`<br><br>Where status is either "ok" or "error"<br>Step count is a value either measured in "steps" or "%"<br>Step goal is a value either measured in "steps" or "%"<br>Distance travelled is a value either measured in "Km" or "miles"<br>Current Screen is between "Steps", "Distance", "Set Goal". Otherwise in the case where screen display cannot be read, "Unknown"<br>Current mode is between "Operational mode" or "Test Mode"<br>Time is the system tick value in ms |
| `fm!switchUnits` | Successful output: `{Status: ok, Message: Units switched to (steps / %) and (Km / miles)}`<br>Unsuccessful output: `{Status: error, Message: Not in Operational Mode}` |
| `fm!setGoal {x}` | Successful output: `{Status: ok, New Step Goal: x, Previous Step Goal: x}`<br>Unsuccessful output: `{Status: error, Message: "Invalid goal value."}` |
| `fm!reset` | `{Status: ok, Device State: Reset!}`<br>On the OrbitOLED board, there is a flash message showing "Reset!" |
| `fm!switchModes` | `{Status: ok, Current Mode: x}` |
| `fm!setStep {x}` | Successful output: `{Status: ok, New Step Count: x}` <br> Unsuccessful output: `{Status: error, Message: "Invalid step value."}`|
| `fm!getCommands` | `{Status: ok, Message: Please use the following commands,`<br>`Commands:  "fm!get" "fm!switchUnits" "fm!setGoal {x}" "fm!reset" "fm!switchModes" "fm!setStep {x}" "fm!getCommands"}` |
| Any command that does not begin with the prefix `fm!` | `{Status: error, Message: Invalid prefix, please begin command with 'fm!'}` |
| Any command that begins with the prefix `fm!` but not in the `fm!getCommands` list | `{Status: error, Message: Unknown command."}` |


## Modes

The Fitness Monitor has two different modes:

>**1. Operational Mode** : UP and DOWN buttons control units, step goals, and reset behaviour
>
>**2. Test Mode** : UP and DOWN buttons provide direct control over stored steps and distance

The mode is determined by the state of the SW1 input and also by the serial monitor command `fm!switchModes`


## Updated Behaviour

While maintaining the behaviour of Fitness Montior V1.0 as outlined in the fm-v1-specifications, additional behaviour has been added to V2.0 including the following to provide a client/server interface:  


>**1.** The Fitness Monitor behaves like a server that produces a single response to each command or query from the client 
>
>**2.** The Fitness Monitor formats all responses as strings containing JSON objects. 
>
>**3.** Every response from the Fitness Monitor begins with a "status" field with a value of "ok" (indicating that the command or query was successful) or "error" (indicating that the command or query failed or was not understood). 
>
>**4.** The Fitness Monitor should provides a set of commands that allow the client to perform all actions available through the user interface, including  
>
>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;**4.1.** The Fitness Monitor allows the user to select the units used to display the steps and distance through the `fm!switchUnits` command.
>
>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;**4.2.** The Fitness Monitor allows the user to set a step goal used to display on the Tiva board through the `fm!setGoal` command.
>
>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;**4.3** The Fitness Monitor displays progress towards the current step goal through the `fm!get` command.
>
>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;**4.4** The Fitness Monitor notifies the user when a goal is completed through a flash message and `fm!get` command.
>
>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;**4.5** The Fitness Monitor allows the user to reset the device state, clearing stored data for step count, distance travelled, time since last reset, and sets the step goal to a default value of 1000 through the `fm!reset` command. The command follows as shown in the table.
>| Stored Value   | Default   |
>| ---            | ---       |
>| steps          | 0         |
>| distance       | 0         |
>| time           | 0         |
>| goal           | 1000      |  
><br>
>
>**4.6** The Fitness Monitor allows the user to switch between "Operational Mode" and "Test Mode" using the `fm!switchMode` command. 
>
>**4.7** While the Fitness Monitor is in "test mode", the user should is able to modify the step count and distance without making any physical steps through the `fm!setStepCount` command.   
>
>**5.** Each command or query must be prefixed by the string `fm!"`. 
>
>**6.** The Fitness Monitor gives a response to the commands outlined in the "Outputs of Serial Interface" section.   



