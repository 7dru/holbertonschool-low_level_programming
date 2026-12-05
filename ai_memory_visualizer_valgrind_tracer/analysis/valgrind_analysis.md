# Valgrind Memory Analysis

## 1. Issue Classification and Memory Misuse
- **Invalid read / Invalid write (use-after-free):** Dereferencing a heap pointer after `free` releases the underlying heap block; the object lifetime ended at `free`.
- **Invalid read / Invalid write (out-of-bounds):** Accessing bytes outside the allocated heap block or stack array bounds violates spatial bounds of that object.
- **Conditional jump or move depends on uninitialised value(s):** Reading uninitialized stack or heap bytes before initialization causes undefined control or data flow.
- **Memory leak (definitely lost / leak due to lost ownership):** Overwriting or losing the last pointer referencing a live heap allocation before calling `free` prevents reclaiming that heap block.

## 2. Lifetime and Aliasing Mapping
- **Stack frames vs. heap blocks:** Stack frames end on function return; heap objects persist until `free` regardless of whether a local pointer goes out of scope.
- **Aliased pointers:** When two pointers hold the same heap address, freeing via one ends the pointee lifetime for all aliases.

## 3. AI Interpretation Error and Correction
- **Incorrect AI Claim:** Valgrind reporting `definitely lost` after a helper function returns means the local pointer variable on the stack leaked memory.
- **Why Incorrect:** A local stack variable is reclaimed automatically when the function frame pops; the actual leak is the heap allocation whose address was held by that pointer without a prior `free` or returned/stored reference (leak due to lost ownership).
- **Correction:** Distinguished stack pointer frame teardown from heap block ownership and classified the issue as a heap leak due to lost ownership.
