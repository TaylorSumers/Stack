#ifndef STACK_TESTS_H
#define STACK_TESTS_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"

// Each test must provide passed variable and cleanup label
#define TEST_CHECK(condition)                                                \
  do {                                                                       \
    if (!(condition)) {                                                      \
      fprintf(stderr, "%s:%d: check failed: %s\n",                           \
              __FILE__, __LINE__, #condition);                               \
      passed = false;                                                        \
      goto cleanup;                                                          \
    }                                                                        \
  } while (0)

typedef struct TestCase {
    const char* name;
    bool (*run)(void);
} TestCase;

static inline int TestRun(const TestCase* tests, size_t count) {
  size_t failed = 0;

  for (size_t i = 0; i < count; i++) {
    bool passed = tests[i].run();
    printf("[%s] %s\n", passed ?  GREEN "PASS" RESET : RED "FAIL" RESET, tests[i].name);
    if (!passed) {
      failed++;
    }
  }

  printf("\n%lld/%lld tests passed\n", count - failed, count);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

#endif //STACK_TESTS_H
