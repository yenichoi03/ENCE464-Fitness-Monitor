# ADR-8: Serial Hardware Abstraction

**Status**: Accepted 

## Context

A goal of this project is to allow for a future wireless communication module
to talk to the fitness monitor via a serial interface. 

We do not know the hardware that will be implemented and there we must design the software in a manner that will allow for easier integration with a different wireless platform.

_What is the context of the decision and the issue that needs to be resolved?

## Decision

We decided to implement a hardware abstraction layer that will sit between the serial command processing module and the actual hardware implementation to allow for greater portability of the tracker.

## Consequences

Must design any hardware implementation functions to have the same function signature as the HAL which will allow the compiler to find the correct definitions of the functions.

The HAL must make no reference to specific hardware.