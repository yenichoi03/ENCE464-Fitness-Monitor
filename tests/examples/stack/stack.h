#ifndef STACK_H_
#define STACK_H_

// *******************************************************
// 
// stack.h
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include <stdint.h>

typedef struct Stack Stack_t;

Stack_t* InitStack(uint32_t stackSize);
uint32_t GetStackSize(Stack_t* stack);
void PushStack(Stack_t* stack, uint32_t value);
uint32_t PopStack(Stack_t* stack);

#endif /*STACK_H_*/
