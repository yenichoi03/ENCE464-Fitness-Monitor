# ADR-4: Display hardware abstraction

**Status**: Accepted

## Context
We want to ensure that the current display module for the fitness monitor does not depend on the Orbit OLED and Tiva hardware. This lack of dependency ensures that the fitness monitors display functionality can be ported to a different display.  

## Decision

We propose to introduce a display_hal.h hardware abstraction interface and a tiva/Orbit OLED specific display_hal_orbit.c function where tiva/Orbit dependencies
are placed.

## Consequences

This decision required a change to test_files which test the functionality of the code. Encapsulation of different functions meant they were no longer as easy to test.
 