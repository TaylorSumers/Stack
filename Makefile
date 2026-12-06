CC := gcc
CFLAGS := -std=c23 -g3 -O0 -Wall -Wextra -Wpedantic -Iinclude

APP := app.exe
TEST_APP := tests/list_tests.exe

APP_SOURCES := \
	src/dump.c \
	src/stack.c \
	main.c

# TEST_SOURCES := \
# 	src/stack.c \
# 	tests/stack_tests.c

HEADERS := \
	include/stack.h

.PHONY: all run test clean

all: $(APP)

$(APP): $(APP_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@

run: $(APP)
	./$(APP)

# $(TEST_APP): $(TEST_SOURCES) $(HEADERS) tests/list_tests.h
# 	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $@

# test: $(TEST_APP)
# 	./$(TEST_APP)

clean:
	$(RM) $(APP) $(TEST_APP)
