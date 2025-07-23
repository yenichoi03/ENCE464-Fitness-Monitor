#include "unity.h"

#include "stack.h"

#define DEFAULT_STACK_SIZE 10

static Stack_t* stack;

void setUp(void)
{
    stack = InitStack(DEFAULT_STACK_SIZE);
}

void tearDown(void)
{
    
}

void test_when_stack_created_then_size_is_zero(void)
{
    TEST_ASSERT_EQUAL(0, GetStackSize(stack));
}