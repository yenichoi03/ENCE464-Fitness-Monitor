# ADR-2: Accelerometer Read Abstraction

**Status**: Accepted 

## Context

We want the ability to move the fitness monitor onto new hardware. As of FMV1, the software and specific hardware implementations were tightly coupled and to move to a new hardware platform would result in large amounts of the program code being modified. As such, all accelerometer functions should be generalised until the final hardware specific implementation.

The final abstraction layer should allow for changing the hardware specific implementation of the fitness monitor by changing the hardware implementation file and compiler settings. The main bulk of the codebase should be minimally changed to support a hardware change.

The main option, as taught in ENCE464 lectures, is the concept of dependency inversion. The accelerometer read functions will depend on functions declared in a HAL. The hardware specific implementation will also depend on the HAL to implement the correct function signature that will be picked up by the linker.

High levels of abstraction can hide the true meaning of a function from the user. If the abstraction is too deep, this can make it difficult for future developers to understand the codebase to then make modifications. However, abstraction will allow us to change the specific hardware platform of the fitness monitor with minimal friction, allowing greater portability.

## Decision

We have decided to implement an ACCELEROMETER_READ module that will depend on an ACCELEROMETER_HAL hardware abstraction layer. The HAL will define functions for initialising and reading from the accelerometer and return an expected format. We will then create a hardware implementation for the TIVA hardware platform to be used for FMV2.

## Consequences

We will need to perform a series of major modifications to the current system for reading from the accelerometer to achieve our desired architecture, however this will help solve our future goal of hardware portability.