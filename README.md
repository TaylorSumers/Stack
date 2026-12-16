# Stack

An educational implementation of a dynamic stack (LIFO) in C23. The buffer grows as elements are pushed. The public API is declared in [`include/stack.h`](include/stack.h).

## Build and test

Building on Windows requires MinGW GCC with `-std=c23` support and GNU Make. Run these commands from the repository root.

```powershell
mingw32-make       # Build the application and tests
mingw32-make test  # Run the stack tests
```

## Diagnostics

The stack checks canaries at both ends of the buffer and verifies the integrity of data and metadata using FNV-1a hashes. Unused slots are filled with `POISON`. Text dumps are written to `dumps/` relative to the working directory.

In `include/stack.h`, `STKDEBUG` enables debug checks, `CANARY_PROTECTION` enables canary checks, and `HASH_PROTECTION` enables hash-based integrity checks. Automatic dumps require both `AUTO_DUMP` and `STKDEBUG`.
