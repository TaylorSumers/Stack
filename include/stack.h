#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdint.h>

#define STKDEBUG
#define CANARY_PROTECTION
#define HASH_PROTECTION
#define AUTO_DUMP

#ifdef STKDEBUG
    #define ON_DBG(...) __VA_ARGS__
    #else
    #define ON_DBG(...)
#endif

typedef int StackElem;
extern const StackElem POISON;
#ifdef CANARY_PROTECTION
    extern const StackElem CANARY;
#endif


typedef enum DumpMode {
    FIELDS_ONLY,
    WITH_ELEMENTS
} DumpMode;

typedef struct Stack{
#ifdef STKDEBUG
    const char* name;
    const char* file;
    const char* func;
    int line;
#endif

#ifdef HASH_PROTECTION
    uint64_t data_hash;
    uint64_t meta_hash;
#endif

    StackElem* buffer;
    size_t head;
    size_t capacity;
} Stack;

void StackDump(const Stack* stack, const char* file, const char* func, DumpMode dump_mode);

int StackVerify(const Stack* stack);

void StackDtor(Stack* stack);

int StackCtor(Stack* out_stack, const StackElem* values, size_t values_size ON_DBG(, const char* name, const char* file, const char* func, int line));

int StackPush(Stack* stack, StackElem value);

int StackPop(Stack* stack);

bool StackTop(const Stack* stack, StackElem* out_value);

size_t StackSize(const Stack* stack);

int StackClear(Stack* stack);

#endif //STACK_H