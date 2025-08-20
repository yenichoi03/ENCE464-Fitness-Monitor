# ADR-3: ADC hardware abstraction

**Status**: Accepted

## Context
We want to ensure that the ADC_read module has no dependencies on the current Tiva hardware.
This design decision is to ensure that future updates to the fitness monitor's hardware do not affect 
the functionality of the ADC. To resolve this issue, all instances of functions and definitions that depend on
the Tiva Board's ADC library need to be removed. To retain functionality, an abstraction layer module is introduced to
invert the dependency of the ADC module. The benefits of this design decision are that future hardware platforms can be
easily introduced without the core stepcounter hardware needing to change. The drawbacks of this implementation are that
it increases complexity in the code. 

## Decision

We propose to introduce a adc_hal.h hardware abstraction interface and a tive specific adc_hal_tiva.c function where tiva dependencies
are placed.

## Consequences

This decision required a change to test_files which test the functionality of the code. Encapsulation of different functions meant
they were no longer as easy to test.