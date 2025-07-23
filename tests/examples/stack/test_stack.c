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

void test_when_stack_with_one_item_popped_then_value_is_returned(void)
{
    PushStack(stack, 42);

    uint32_t value = PopStack(stack);

    TEST_ASSERT_EQUAL(42, value);
}

void test_when_multiple_items_pushed_then_size_is_correct(void)
{
    for ( uint32_t i = 0; i < DEFAULT_STACK_SIZE; i++ ) {
        PushStack(stack, i * i);
    }

    TEST_ASSERT_EQUAL(DEFAULT_STACK_SIZE, GetStackSize(stack));
}

void test_when_multiple_items_popped_then_order_is_correct(void)
{
    for ( uint32_t i = 0; i < DEFAULT_STACK_SIZE; i++ ) {
        PushStack(stack, i * i);
    }

    uint32_t value = PopStack(stack);
    TEST_ASSERT_EQUAL(81, value);

    value = PopStack(stack);
    TEST_ASSERT_EQUAL(64, value);

    value = PopStack(stack);
    TEST_ASSERT_EQUAL(49, value);

    value = PopStack(stack);
    TEST_ASSERT_EQUAL(36, value);

    value = PopStack(stack);
    TEST_ASSERT_EQUAL(25, value);

    value = PopStack(stack);
    TEST_ASSERT_EQUAL(16, value);
}