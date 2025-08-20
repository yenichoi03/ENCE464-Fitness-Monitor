# ADR-N: User input module

**Status**: Accepted 

## Context
The requirement 7 of fitness-monitor-v2 state that the fitness monitor should provide a client/server interface to a mobile app. This implementation will require the abstraction of user inputs to the fitness monitor. Instead of the user inputs depending directly on the buttons and switches of the tiva board, a level of abstraction is required such that user inputs over either wifi or bluetooth can be implemented without affected the core functionality of the fitness monitor.  


## Decision

We propose to rename the button_manager module to the user_input module and abstract all tiva hardware dependent functionality to a user_input_hal_tiva.c along with a user_input_hal.h hardware abstraction interface.

## Consequences

This level of implementation may become dated over time if more complex user inputs to the fitness monitor are introduced.
 
