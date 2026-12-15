#ifndef STACK_STACK_HASH_H
#define STACK_STACK_HASH_H

#include "stack.h"

int CheckMetaHash(const Stack* stack, char* error_buffer);
int CheckDataHash(const Stack* stack, char* error_buffer);
void SetStackHash(Stack* stack);

#endif //STACK_STACK_HASH_H
