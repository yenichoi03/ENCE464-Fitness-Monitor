// *******************************************************
// 
// stack.c
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include "stack.h"
#include <stdlib.h>

struct Stack {
    uint32_t maxStackSize;
    uint32_t currentSize;
};

Stack_t *InitStack(uint32_t stackSize)
{
    Stack_t *stack = (Stack_t *)malloc(sizeof(Stack_t));
    stack->currentSize = 0;
}

uint32_t GetStackSize(Stack_t *stack)
{
    return stack->currentSize;
}

void PushStack(Stack_t *stack, uint32_t value)
{
    stack->currentSize++;
}

uint32_t PopStack(Stack_t *stack)
{
    stack->currentSize--;
    return 0;
}
