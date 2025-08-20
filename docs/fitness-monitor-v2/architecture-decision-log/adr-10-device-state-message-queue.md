# ADR-10: Device State message queue

**Status**: Rejected

## Context
The device state is a globally required data structure that, in its v1 implementation, is read and written to in multiple locations. This results in frequent read/write access of the state data type. One issue with this globally accessed variable is multiple functions accessing memory locations at the same time. 

To prevent memory race conditions, we propose a message queue based device state update architecture. This implementation will create message ques for updating the device state data type. 

## Decision
Ultimately this implementation was not chosen. A mutex shieled encapsulated device state structure module was chosen instead.

 