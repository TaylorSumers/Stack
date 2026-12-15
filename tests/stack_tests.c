//
// Created by suvor on 15.12.2026.
//

#include "stack_tests.h"

#define TEST_STACK_CTOR(stack, values, count)                                  \
  StackCtor(&(stack), (values), (count)                                        \
            ON_DBG(, #stack, __FILE__, __func__, __LINE__))

static bool TestStackCtor(void) {
  bool passed = true;
  Stack stack = {0};
  StackElem values[] = {10, -1, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);
  const int ctor_result = TEST_STACK_CTOR(stack, values, count);
  StackElem actual = 0;

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackSize(&stack) == count);
cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}


static bool TestStackPush(void) {
  bool passed = true;
  Stack stack = {0};
  const int ctor_result = TEST_STACK_CTOR(stack, NULL, 0);
  StackElem actual = 0;

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackPush(&stack, -7) == EXIT_SUCCESS);
  TEST_CHECK(StackTop(&stack, &actual));
  TEST_CHECK(actual == -7);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

static bool TestStackPop(void) {
  bool passed = true;
  Stack stack = {0};
  const StackElem values[] = {10, 20};
  const int ctor_result = TEST_STACK_CTOR(stack, values, 2);
  StackElem actual = 0;

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackPop(&stack) == EXIT_SUCCESS);
  TEST_CHECK(StackTop(&stack, &actual));
  TEST_CHECK(actual == 10);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

static bool TestStackTop(void) {
  bool passed = true;
  Stack stk_test_top = {0};
  const StackElem values[] = {10, -1, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);
  const int ctor_result = TEST_STACK_CTOR(stk_test_top, values, count);
  StackElem actual = 0;

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackTop(&stk_test_top, &actual));
  TEST_CHECK(actual == values[count - 1]);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stk_test_top);
  }
  return passed;
}

static bool TestStackSize(void) {
  bool passed = true;
  Stack stack = {0};
  const int ctor_result = TEST_STACK_CTOR(stack, NULL, 0);

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackSize(&stack) == 0);
  TEST_CHECK(StackPush(&stack, 10) == EXIT_SUCCESS);
  TEST_CHECK(StackPush(&stack, 20) == EXIT_SUCCESS);
  TEST_CHECK(StackSize(&stack) == 2);
  TEST_CHECK(StackPop(&stack) == EXIT_SUCCESS);
  TEST_CHECK(StackSize(&stack) == 1);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

static bool TestStackClear(void) {
  bool passed = true;
  Stack stack = {0};
  const StackElem values[] = {10, -1, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);
  const int ctor_result = TEST_STACK_CTOR(stack, values, count);
  StackElem actual = 0;

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  TEST_CHECK(StackClear(&stack) == EXIT_SUCCESS);
  TEST_CHECK(StackSize(&stack) == 0);
  TEST_CHECK(stack.capacity >= count);
  for (size_t i = 0; i < count; ++i) {
    TEST_CHECK(stack.buffer[i] == POISON);
  }

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

static bool TestStackGrowthPreservesLifo(void) {
  bool passed = true;
  Stack stack = {0};
  const StackElem values[] = {11, -7, 0, 25, -12, POISON, 19, 33, -41};
  const size_t count = sizeof(values) / sizeof(values[0]);
  const int ctor_result = TEST_STACK_CTOR(stack, values, 1);

  TEST_CHECK(ctor_result == EXIT_SUCCESS);
  for (size_t i = 1; i < count; ++i) {
    TEST_CHECK(StackPush(&stack, values[i]) == EXIT_SUCCESS);
  }
  TEST_CHECK(StackSize(&stack) == count);
  for (size_t remaining = count; remaining > 0; --remaining) {
    StackElem actual = 0;
    TEST_CHECK(StackTop(&stack, &actual));
    TEST_CHECK(actual == values[remaining - 1]);
    TEST_CHECK(StackPop(&stack) == EXIT_SUCCESS);
  }
  TEST_CHECK(StackSize(&stack) == 0);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

static bool TestStackCtorRejectsOversizedInput(void) {
  bool passed = true;
  Stack stack = {0};
  const StackElem value = 10;
  const int ctor_result = TEST_STACK_CTOR(stack, &value, SIZE_MAX);

  TEST_CHECK(ctor_result == EXIT_FAILURE);

cleanup:
  if (ctor_result == EXIT_SUCCESS) {
    StackDtor(&stack);
  }
  return passed;
}

int main(void) {
  const TestCase tests[] = {
    // {"StackCtor", TestStackCtor},
    // {"StackPush", TestStackPush},
    // {"StackTop", TestStackTop},
    // {"StackPop", TestStackPop},
    // {"StackSize", TestStackSize},
    // {"StackClear", TestStackClear},
    {"Growth preserves LIFO order", TestStackGrowthPreservesLifo},
    //{"StackCtor rejects SIZE_MAX", TestStackCtorRejectsOversizedInput},
  };

  return TestRun(tests, sizeof(tests) / sizeof(tests[0]));
}
