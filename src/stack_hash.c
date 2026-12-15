#include "stack.h"
#include "stack_hash.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


static const uint64_t FNV_PRIME = UINT64_C(1099511628211);
static const uint64_t FNV_OFFSET = UINT64_C(14695981039346656037);

#ifdef HASH_PROTECTION
static uint64_t HashBytes(uint64_t hash, const void* data, size_t size){
  const unsigned char* bytes = data;

  for (size_t i = 0; i < size; i++) {
    hash ^= bytes[i];
    hash *= FNV_PRIME;
  }
  return hash;
}

static uint64_t StackDataHash(const Stack* stack){
  return HashBytes(FNV_OFFSET, stack->buffer, stack->capacity * sizeof(*stack->buffer));
}

static uint64_t StackMetaHash(const Stack* stack){
  uint64_t hash = FNV_OFFSET;
  hash = HashBytes(hash, &stack->head, sizeof(stack->head));
  hash = HashBytes(hash, &stack->capacity, sizeof(stack->capacity));
  hash = HashBytes(hash, &stack->buffer, sizeof(stack->buffer));
  return HashBytes(hash, &stack->data_hash, sizeof(stack->data_hash));
}
#endif


int CheckMetaHash(const Stack* stack, char* error_buffer) {
#ifdef HASH_PROTECTION
  uint64_t hash = StackMetaHash(stack);
  if (stack->meta_hash != hash) {
    sprintf(error_buffer, "Invalid meta hash: [%zu], expected: [%zu]", stack->meta_hash, hash);
    return EXIT_FAILURE;
  }
#endif
  return EXIT_SUCCESS;
}


int CheckDataHash(const Stack* stack, char* error_buffer) {
#ifdef HASH_PROTECTION
  uint64_t hash = StackDataHash(stack);
  if (stack->data_hash != hash) {
    sprintf(error_buffer, "Invalid data hash: [%zu], expected: [%zu]", stack->data_hash, hash);
    return EXIT_FAILURE;
  }
#endif
  return EXIT_SUCCESS;
}

void SetStackHash(Stack* stack) {
#ifdef HASH_PROTECTION
  stack->data_hash = StackDataHash(stack);
  stack->meta_hash = StackMetaHash(stack);
#endif
}
