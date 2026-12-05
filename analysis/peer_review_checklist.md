# Peer Review Readiness Check

- **Memory Model:** Stack frames end on function return; heap blocks persist until `free` and belong to the owning caller/module that must free them.
- **Pointers & Aliasing:** Multiple pointers holding the same address share pointee lifetime; freeing via one leaves all aliases dangling (use-after-free if dereferenced).
- **Valgrind Interpretation:** Each diagnostic maps to a concrete misuse (invalid read/write, uninitialized read, or leak due to lost ownership), explained independently of raw tool logs.
- **Crash Root Cause:** `SIGSEGV` is the deterministic kernel/MMU result of prior undefined behavior (dangling dereference or out-of-bounds access), not a circular cause.
- **Critical AI Use:** AI suggestions are treated as hypotheses and audited against actual code and memory lifetimes, documenting where AI confused pointer storage with pointee lifetime or suggested ineffective `NULL` checks on dangling pointers.
