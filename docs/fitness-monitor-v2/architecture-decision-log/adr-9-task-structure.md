# ADR-9: Verb phrase related to decision

**Status**: Accepted 

## Context
The introduction of a real time operating system (freeRTOS) has allowed for tasks to be better scheduled. Bellow is the proposed task fitness monitor v2 task structure. Adding the StepCountTask task which operates asynchronously means that there is lower load on the CPU as task only needs to execute when there is a accelerometer reading in the queue. All tasks read and write to the device state module which is protected but the mutex functionality. 

| Task          | Description                                                                                      | Execution Frequency | Priority (highest num = highest priority) | Stack Size |
|---------------|--------------------------------------------------------------------------------------------------|---------------------|-------------------------------------------|------------|
| IOTask        | Updates user input & polls the adc                                                               | 75 Hz               | 2                                         |       150 words    |
| AcclTask      | Collects accelerometer readings and sends them to a message que                                  | 200 Hz              | 3                                         |     75 words      |
| DisplayTask   | Displays the relevant info depending on the device state                                         | 5 Hz                | 1                                         |    175 words       |
| StepCountTask | Collects accelerometer readings for the message que and determines whether a step was registered | Asynchronous        | 3                                    |  100 words        |
|SerialDebugTask | Optional task for  debugging the system using the serial monitor | 100 Hz | 1 | 150 words

## Decision

This task structure implementation was ultimately what we chose for our task architecture.

## Consequences

An analysis will need to be performed on what the optimal stack size which should be allocated to each task. Allocating too much memory is a waste of resources but allocating too little will cause context overflow for different tasks.

Update: stack analysis has been complete. Stack size definitions can be found in src/settings.h.
