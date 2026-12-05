# Memory Maps and Pointer Analysis

## 1. Stack vs. Heap Memory Model
- **Stack:** Managed via stack frames on function entry and exit; local variables live only while their frame is active.
- **Heap:** Managed via `malloc`, `calloc`, `realloc`, and `free`; persists until freed or process exit.

## 2. Execution Checkpoints & Aliasing
- **Function Entry & Exit:** Stack frame is pushed on entry and popped on return; returning a local stack address creates a dangling pointer.
- **Pointer Aliasing:** `int *b = a;` makes `a` and `b` aliases storing the same address; writes via `*b` affect the shared object read via `*a`.
- **Reassignment & `free`:** `free(a)` frees the heap block; both `a` and alias `b` become dangling pointers and must not be dereferenced.

## 3. Documented AI Error and Correction
- **Incorrect AI Claim:** `int *alias = heap_ptr;` copies the heap buffer, and `free(heap_ptr);` leaves `alias` safe to read on the stack.
- **Why Wrong:** `alias` is a stack variable holding the same heap address, not a separate heap copy; `free(heap_ptr)` frees the shared heap block, making `*alias` a use-after-free bug.
- **Correction:** Separated pointer storage from pointee lifetime and marked all aliases as dangling after `free`.
