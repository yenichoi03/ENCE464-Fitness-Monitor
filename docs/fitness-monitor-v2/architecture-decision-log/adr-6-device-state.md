# ADR-6: Device State Encapsulation and Protection

**Status**: Accepted

## Context

The original fitness monitor implemented a struct that would store the current state of all properties of the monitor, named ```deviceState_t```. This was useful as many of the functions required similar properties at differing times. However, this device state was exposed to the entire project so that any function could read from and write to a required property. This increases coupling between modules and increases the chances of race conditions during asynchronous behaviour.

The goal is to encapsulate the device state such that the actual object is not globally exposed. It is also important to account for race conditions as tasks in FreeRTOS are asynchronous and this can lead to undefined/incorrect behaviour if multiple tasks are accessing the same property.

There are several options available including a message queue per property of device state, or an encapsulated module that is protected from race conditions.

Message queues are harder to implement, however required heap allocated memory per queue which can be a bottleneck in resource constraint systems.
An encapsulated module is easy to implement, but we are susceptible to missing important actions for each getter/setter pair.

## Decision

We have decided to encapsulate the device state in a separate module. This will allow any function to access the device state without direct contact with the struct. We will also have to implement mutexes for each setter method. This will ensure that each setter is protected from multiple simultaneous accesses that lead to incorrect behaviour.

## Consequences

Mutexes allow for safe usage of shared resources but care must be taken so that a mutex is unlocked at the moment it is no longer needed, which will stop the program from hanging.
