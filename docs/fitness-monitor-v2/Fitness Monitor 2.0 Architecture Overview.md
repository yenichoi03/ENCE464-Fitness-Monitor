<h1>Fitness Monitor 2.0 Architecture Overview</h1>

Description: A brief high-level overview of the software architecture of the Fitness Monitor 2.0
\
Author(s): Seamus Moran-Tanner, Yeni Choi, Shenal Mindula Herath Mudiyanselange
\
Date: 08/20/2025

## Module Architecture
The aim of the current v2 module architecture was to eliminate as many of the hardware specific dependencies as possible. Figure 1 provides a diagram of dependency tree of the fitness monitor. All modules within the encapsulated layer do not depend on hardware specific functionality to operate correctly. 

The abstraction of hardware was achieved through hardware abstraction layer modules which allow for alternate hardware implementations of features such as the ADC, accelerometer or Orbit OLED display. Future development for the fitness monitor may include wifi or bluetooth functionality and/or changing microcontrollers to an ESP32 etc. These abstraction layers allow for these changes to be made without compromising the core functionality of the code.


<img src="figures/File Dependency.png">
Figure 1: Fitness Monitor Module Architecture 

## Task Structure

The fitness monitor v2.0 task scheduling has moved away from an interrupt driven flag based task scheduler to a real time operating system kernel ([freeRTOS](https://www.freertos.org/)). The fitness monitor v2.0's functionality is separated into different tasks run at different frequencies as provided in Table 1. The [cgraphstack](https://eng-git.canterbury.ac.nz/allan.mcinnes/cgraphstack) tool was also used to find the appropriate memory allocation to each task. 



Table 1: Task information table outlining execution time, priority levels and stack size.
| Task          | Description                                                                                      | Execution Frequency | Priority (high num = high priority) | Stack Size |
|---------------|--------------------------------------------------------------------------------------------------|---------------------|-------------------------------------------|------------|
| IOTask        | Updates user input & polls the adc                                                               | 75 Hz               | 2                                         |       150 words    |
| AcclTask      | Collects accelerometer readings and sends them to a message que                                  | 200 Hz              | 3                                         |     75 words      |
| DisplayTask   | Displays the relevant info depending on the device state                                         | 5 Hz                | 1                                         |    175 words       |
| StepCountTask | Collects accelerometer readings for the message que and determines whether a step was registered | Asynchronous        | 3                                    |  100 words        |
|SerialDebugTask | Optional task for  debugging the system using the serial monitor | 100 Hz | 1 | 150 words
|SerialJSONTask | Checks serial interface for commands then builds the command string & sends for validation and processing | 10 Hz | 2 | 175 words | 


<img src="figures/Task structure.png">

Figure 2: Fitness Monitor Task Structure showing task interdependence
