#include "unity.h"

#include "stack.h"

#define DEFAULT_STACK_SIZE 10

Stack_t* stack;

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

void test_when_stack_empty_pushed_then_size_is_one(void)
{
    PushStack(stack, 42);

    TEST_ASSERT_EQUAL(1, GetStackSize(stack));
}

void test_when_stack_with_one_item_popped_then_size_is_zero(void)
{
    PushStack(stack, 42);

    PopStack(stack);

    TEST_ASSERT_EQUAL(0, GetStackSize(stack));
}