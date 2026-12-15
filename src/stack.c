#include <assert.h>
#include <stdio.h>

#include "stack.h"
#include "stack_hash.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <time.h>



#ifdef STKDEBUG
#define RETURN_IF_STACK_INVALID(stack)          \
    if (StackVerify((stack)) != EXIT_SUCCESS)   \
        return EXIT_FAILURE
#else
#define RETURN_IF_STACK_INVALID(stack) ((void)0)
#endif

#if defined(AUTO_DUMP) && defined(STKDEBUG)
#define STACK_AUTO_DUMP(stack) StackDump(stack, __FILE__, __func__, WITH_ELEMENTS)
#else
#define STACK_AUTO_DUMP(stack) ((void)0)
#endif

#ifdef CANARY_PROTECTION
    const size_t MAX_STACK_CAPACITY = SIZE_MAX / sizeof(StackElem) - 2;
#else
    const size_t MAX_STACK_CAPACITY = SIZE_MAX / sizeof(StackElem);
#endif

const StackElem POISON = 666;
#ifdef CANARY_PROTECTION
    const StackElem CANARY = -666;
#endif


static void PrintError(char* file, int line, char* error){
    assert(file);
    assert(error);

    fprintf(stderr, "%s:%d: %s\n", file, line, error);
}

static int StackRealloc(Stack* stack, size_t new_capacity) {
    assert(stack);
    StackElem* old_buffer = stack->buffer;
    size_t new_buffer_size = new_capacity;
#ifdef CANARY_PROTECTION
    old_buffer--;
    new_buffer_size += 2;
#endif

    StackElem* new_buffer = (StackElem*)realloc(old_buffer, new_buffer_size * sizeof(StackElem));
    if (new_buffer == NULL) {
        PrintError(__FILE__, __LINE__, "realloc failed");
        return EXIT_FAILURE;
    }

#ifdef CANARY_PROTECTION
    new_buffer[0] = CANARY;
    new_buffer[new_buffer_size - 1] = CANARY;
    new_buffer++;
#endif

    for (size_t i = stack->head; i < new_capacity; i++) {
        new_buffer[i] = POISON;
    }

    stack->capacity = new_capacity;
    stack->buffer = new_buffer;

    STACK_AUTO_DUMP(stack);
    return EXIT_SUCCESS;
}

int StackVerify(const Stack* stack) {
    assert(stack);
    char error_buffer[128] = {0};

    if (CheckMetaHash(stack, error_buffer) != EXIT_SUCCESS) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

    if (stack->capacity > MAX_STACK_CAPACITY) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.capacity=%zu is greater than MAX_STACK_CAPACITY=%zu", stack->capacity, MAX_STACK_CAPACITY);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

#ifdef CANARY_PROTECTION
    assert(stack->buffer);
    size_t real_buffer_size = _msize(stack->buffer - 1) / sizeof(StackElem) - 2;
#else
    size_t real_buffer_size = _msize(stack->buffer) / sizeof(StackElem);
#endif

    if (real_buffer_size != stack->capacity) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.capacity=%zu is not equal to buffer size=%zu", stack->capacity, real_buffer_size);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }
    if (stack->head > stack->capacity) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        sprintf(error_buffer, "stack.head=%zu is out of range of stack.buffer[%zu]", stack->head, stack->capacity);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

#ifdef CANARY_PROTECTION
    if (*(stack->buffer - 1) != CANARY || stack->buffer[stack->capacity] != CANARY) {
        StackDump(stack, __FILE__, __func__, WITH_ELEMENTS);
        PrintError(__FILE__, __LINE__, "Canary protection error: canary not found before or after stack buffer");
        return EXIT_FAILURE;
    }
#endif

    if (CheckDataHash(stack, error_buffer) != EXIT_SUCCESS) {
        StackDump(stack, __FILE__, __func__, FIELDS_ONLY);
        PrintError(__FILE__, __LINE__, error_buffer);
        return EXIT_FAILURE;
    }

    //printf("StackVerify not found defects\n");
    return EXIT_SUCCESS;
}

int StackCtor(Stack* out_stack, const StackElem* values, size_t values_size ON_DBG(, const char* name, const char* file, const char* func, int line)){
    assert(out_stack);
#ifdef STKDEBUG
    out_stack->name = name;
    out_stack->file = file;
    out_stack->func = func;
    out_stack->line = line;
#endif

    size_t buffer_size = values_size;
    if (buffer_size > MAX_STACK_CAPACITY) {
        PrintError(__FILE__, __LINE__, "stack is too large");
        return EXIT_FAILURE;
    }
#ifdef CANARY_PROTECTION
    buffer_size += 2;
#endif


    StackElem* buffer = (StackElem*)malloc(buffer_size * sizeof(StackElem));
    if (buffer == NULL) {
        PrintError(__FILE__, __LINE__, "memory allocation error");
        return EXIT_FAILURE;
    }


#ifdef CANARY_PROTECTION
    buffer[0] = CANARY;
    buffer[buffer_size - 1] = CANARY;
    buffer++;
#endif
    if (values_size != 0) {
        memcpy(buffer, values, values_size * sizeof(StackElem));
    }

    out_stack->buffer = buffer;
    out_stack->capacity = values_size;
    out_stack->head = values_size;

#ifdef HASH_PROTECTION
    SetStackHash(out_stack);
#endif

    STACK_AUTO_DUMP(out_stack);
    return EXIT_SUCCESS;
}

void StackDtor(Stack* stack) {
    assert(stack);
    STACK_AUTO_DUMP(stack);

    StackElem* buffer = stack->buffer;

#ifdef CANARY_PROTECTION
    buffer--;
#endif

    free(buffer);
}

int StackPush(Stack* stack, StackElem value) {
    assert(stack);
    RETURN_IF_STACK_INVALID(stack);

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

    SetStackHash(stack);
    STACK_AUTO_DUMP(stack);
    return EXIT_SUCCESS;
}

int StackPop(Stack* stack) {
    assert(stack);
    RETURN_IF_STACK_INVALID(stack);
    
    if (stack->head > 0) {
        stack->buffer[--stack->head] = POISON;
    }

    SetStackHash(stack);
    STACK_AUTO_DUMP(stack);
    return EXIT_SUCCESS;
}

bool StackTop(const Stack* stack, StackElem* out_value) {
    assert(stack);
    #ifdef STKDEBUG
        if (StackVerify(stack) != EXIT_SUCCESS)
            return false;
    #endif


    if (stack->head == 0) {
        return false;
    }
    *out_value = stack->buffer[stack->head - 1];
    STACK_AUTO_DUMP(stack);
    return true;
}

size_t StackSize(const Stack* stack) {
    assert(stack);

    STACK_AUTO_DUMP(stack);
    return stack->head;
}

int StackClear(Stack* stack) {
    assert(stack);
    RETURN_IF_STACK_INVALID(stack);

    for (size_t i = 0; i < stack->head; i++) {
        stack->buffer[i] = POISON;
    }
    stack->head = 0;

    SetStackHash(stack);
    STACK_AUTO_DUMP(stack);
    return EXIT_SUCCESS;
}