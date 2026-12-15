#include <direct.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "stack.h"
#include "../include/stack.h"

const char* DUMP_DIR = "dumps";
static size_t g_dump_counter = 0;

static void GetTimestamp(char* timestamp, size_t timestamp_size) {
  time_t now = time(NULL);
  const struct tm* local_time = localtime(&now);
  strftime(timestamp, timestamp_size, "%Y-%m-%d_%H-%M-%S", local_time);
}

static int CreateDumpDir() {
  if (_mkdir(DUMP_DIR) == -1 && errno != EEXIST) {
    perror(DUMP_DIR);
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

#ifdef STKDEBUG
static int AppendToFile(const Stack* stack, const char* timestamp, const char* file, const char* func, DumpMode dump_mode) {
  char dump_path[32];
  snprintf(dump_path, sizeof(dump_path), "%s/%s.txt", DUMP_DIR, timestamp);

  FILE* dump_file = fopen(dump_path, "a");
  if (dump_file == NULL) {
    perror(dump_path);
    return EXIT_FAILURE;
  }

  fprintf(dump_file, "%s:%s:\n"
          "Stack \"%s\" [%p] created by %s() at %s:%d\n"
          "capacity = %zu\nhead = %zu\n",
          file, func, stack->name, (void *)stack, stack->func,
          stack->file, stack->line, stack->capacity, stack->head);
  if (dump_mode == WITH_ELEMENTS) {
    for (size_t i = 0; i < stack->capacity; i++) {
      fprintf(dump_file, "%s[%zu] = %d%s\n",
        i < stack->head ? "* " : "  ", i, stack->buffer[i], stack->buffer[i] == POISON ? " (POISON)" : "");
    }
  }
  fprintf(dump_file, "\n");
  fclose(dump_file);

  return EXIT_SUCCESS;
}
#endif

void StackDump(const Stack* stack, const char* file, const char* func, DumpMode dump_mode) {
#ifdef STKDEBUG
  static char timestamp[32];
  if (g_dump_counter == 0) {
    GetTimestamp(timestamp, sizeof(timestamp));

    if (CreateDumpDir() == EXIT_FAILURE) {
      return;
    }
  }

  AppendToFile(stack, timestamp, file, func, dump_mode);
  g_dump_counter++;
#endif
}
