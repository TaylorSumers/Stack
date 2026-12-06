#include <assert.h>
#include <stdio.h>

#include "stack.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <time.h>


const size_t MAX_STACK_CAPACITY = SIZE_MAX / sizeof(StackElem);

static void PrintError(char* file, int line, char* error){
    assert(file);
    assert(error);

    fprintf(stderr, "%s:%d: %s\n", file, line, error);
}

static int StackRealloc(Stack* stack, size_t new_capacity) {
    assert(stack);
    StackElem* new_buffer = (StackElem*)realloc(stack->buffer, new_capacity * sizeof(StackElem));
    if (new_buffer == NULL) {
        PrintError(__FILE__, __LINE__, "realloc failed");
        return EXIT_FAILURE;
    }
    for (size_t i = stack->head; i < new_capacity; i++) {
        new_buffer[i] = POISON;
    }

    stack->capacity = new_capacity;
    stack->buffer = new_buffer;
    return EXIT_SUCCESS;
}

int StackVerify(const Stack* stack) {
    assert(stack);

    char error_buffer[128] = {0};
    if (stack->capacity > MAX_STACK_CAPACITY) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.capacity=%zu is greater than MAX_STACK_CAPACITY=%zu", stack->capacity, MAX_STACK_CAPACITY);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

    size_t real_size = _msize(stack->buffer) /sizeof(StackElem);
    if (real_size != stack->capacity) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.capacity=%zu is not equal to buffer size=%zu", stack->capacity, real_size);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }
    if (stack->head > stack->capacity) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.head=%zu is out of range of stack.buffer[%zu]", stack->head, stack->capacity);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

    printf("StackVerify not found defects");
    return EXIT_SUCCESS;
}

int StackCtor(Stack* out_stack, const StackElem* values, size_t len ON_DBG(, const char* name, const char* file, const char* func, int line)){
    assert(out_stack);

#ifdef STKDEBUG
    out_stack->name = name;
    out_stack->file = file;
    out_stack->func = func;
    out_stack->line = line;
#endif

    if (len > MAX_STACK_CAPACITY) {
        PrintError(__FILE__, __LINE__, "stack is too large");
        return EXIT_FAILURE;
    }

    StackElem* buffer = (StackElem*)malloc(len * sizeof(StackElem));
    if (buffer == NULL) {
        PrintError(__FILE__, __LINE__, "memory allocation error");
        return EXIT_FAILURE;
    }

    if (len != 0) {
        memcpy(buffer, values, len * sizeof(StackElem));
    }

    out_stack->buffer = buffer;
    out_stack->capacity = len;
    out_stack->head = len;

    return EXIT_SUCCESS;
}

void StackDtor(Stack* stack) {
    assert(stack);
    free(stack->buffer);
}

int StackPush(Stack* stack, StackElem value) {
    assert(stack);

    if (stack->head == stack->capacity) {
        size_t new_capacity;

        if(stack->capacity == 0){
            new_capacity = 2;
        }
        else if(stack->capacity > MAX_STACK_CAPACITY / 2){
            new_capacity = MAX_STACK_CAPACITY;
        }
        else{
            new_capacity = stack->capacity * 2;
        }

        if (new_capacity == stack->capacity ||
            StackRealloc(stack, new_capacity) != EXIT_SUCCESS) {
            return EXIT_FAILURE;
        }
    }
    stack->buffer[stack->head++] = value;
    return EXIT_SUCCESS;
}

void StackPop(Stack* stack) {
    if (stack->head > 0) {
        stack->buffer[--stack->head] = POISON;
    }
}

bool StackTop(const Stack* stack, StackElem* out_value) {
    if (stack->head == 0) {
        return false;
    }
    *out_value = stack->buffer[stack->head - 1];
    return true;
}

size_t StackSize(const Stack* stack) {
    return stack->head;
}

void StackClear(Stack* stack) {
    for (size_t i = 0; i < stack->head; i++) {
        stack->buffer[i] = POISON;
    }
    stack->head = 0;
}