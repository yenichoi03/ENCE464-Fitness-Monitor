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
    uint32_t *items;
};

Stack_t *InitStack(uint32_t stackSize)
{
    Stack_t *stack = (Stack_t *)malloc(sizeof(Stack_t));
    stack->currentSize = 0;
    stack->maxStackSize = stackSize;
    stack->items = (uint32_t *)calloc(stackSize, sizeof(uint32_t));
}

uint32_t GetStackSize(Stack_t *stack)
{
    return stack->currentSize;
}

void PushStack(Stack_t *stack, uint32_t value)
{
    stack->items[stack->currentSize++] = value;
}

uint32_t PopStack(Stack_t *stack)
{
    return stack->items[--stack->currentSize];
}
