CC := gcc
CFLAGS := -std=c23 -g3 -O0 -Wall -Wextra -Wpedantic -Iinclude -fdiagnostics-color=always

APP := app.exe
TEST_APP := tests/list_tests.exe


STACK_SOURCES := \
 	src/stack.c \
	src/stack_dump.c \
	src/stack_hash.c \

APP_SOURCES := $(STACK_SOURCES) main.c

TEST_SOURCES := $(STACK_SOURCES) tests/stack_tests.c

HEADERS := \
	include/stack.h \
	src/stack_hash.h

.PHONY: all run test clean

all: $(APP) $(TEST_APP)

$(APP): $(APP_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@

run: $(APP)
	./$(APP)

$(TEST_APP): $(TEST_SOURCES) $(HEADERS) tests/stack_tests.h
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $@

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	$(RM) $(APP) $(TEST_APP)
