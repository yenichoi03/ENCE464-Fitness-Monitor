# ADR-7: ADC Averaging

**Status**: Accepted 

## Context

The current implementation was to manipulate the set goal was to directly read from the ADC. However, due to noise, this could cause the desired set point to 
vary without user input, degrading the experience.

We needed to find a solution that would allow us to reduce the effect of noise on this input.

There are several possibilities that implement low pass filters either
on software or on hardware.

Software would be easier to implement and tune but could have bugs depending on the implementation.

Hardware would be harder to implement and tune but is simpler in terms of design.

## Decision

We decided to implement a software based low pass filter in the form of a running average module

## Consequences

We needed to decide on the size of the buffer of each running average to find a balance of heap allocated space and noise attenuation.
 
