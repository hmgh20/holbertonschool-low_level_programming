# AI Memory Visualizer – Memory Maps

## 1. Introduction

This report analyzes four C programs to understand stack frames, heap allocations, pointer aliasing, and memory lifetimes.

All four programs were compiled successfully using the provided Makefile and executed without Valgrind.

## 2. Stack Example (`stack_example.c`)

The program uses recursion through `walk_stack(0, 3)`.

Each recursive call creates a separate stack frame containing its own `depth`, `max_depth`, and `marker` variables.

### Memory Map

```text
STACK (at depth = 3)

| walk_stack(3) | marker = 30 |
| walk_stack(2) | marker = 20 |
| walk_stack(1) | marker = 10 |
| walk_stack(0) | marker = 0  |
| main()                     |
```

The `dump_frame()` function creates three local variables:

- `local_int`: an integer stored on the stack.
- `local_buf[16]`: a local character array stored on the stack.
- `p_local`: a pointer that stores the address of `local_int`.

### Observations

At depth 0, the program printed:

```text
&local_int=0x16ce76ff8
p_local=0x16ce76ff8
local_int=100
```

Both addresses match because `p_local` points to `local_int`.

The recursive calls have distinct stack frames. When a call returns, its local variables reach the end of their lifetime.

The `dump_frame()` calls are temporary and do not remain active throughout the recursive descent.

## 3. Heap Example (`heap_example.c`)

The program creates two `Person` objects, Alice and Bob.

Each person requires two heap allocations:

1. Memory for the `Person` structure.
2. Memory for the person's name.

### Memory Map

```text
STACK                         HEAP

alice ---------------------> Person
                              age = 30
                              name --------> "Alice"

bob -----------------------> Person
                              age = 41
                              name --------> "Bob"
```

### Observations

The program printed:

```text
alice=0x144606040 name=0x144606050 age=30
bob=0x144606060 name=0x144606070 age=41
```

The program frees `bob->name` and `bob`, correctly releasing Bob's allocations.

However, `person_free_partial(alice)` only frees the `Person` structure. Alice's separately allocated name remains allocated and becomes unreachable.

**Result:** A deliberate memory leak.

## 4. Pointer Aliasing (`aliasing_example.c`)

The program allocates an array of five integers and assigns its address to two pointers.

### Memory Map Before Free

```text
STACK                    HEAP

a -----------+
             |
             +----------> [0, 11, 22, 33, 44]
             |
b -----------+
```

Both pointers reference the same allocation.

### After `free(a)`

```text
STACK                    HEAP

a -----------+
             |
             +----------> [FREED MEMORY]
             |
b -----------+
```

Calling `free(a)` ends the lifetime of the allocated array. Both pointers become dangling pointers.

The program subsequently reads `b[2]` and writes to `b[3]`.

The observed output was:

```text
reading b[2]=0
wrote b[3]=1234
```

**Result:** Both operations are use-after-free and cause undefined behavior, even though the program completed execution.

## 5. Crash Example (`crash_example.c`)

The program initializes `n` to zero and calls `allocate_numbers(n)`.

Because `n <= 0`, the function returns `NULL` without allocating memory.

### Memory Map

```text
STACK                    HEAP

n = 0                    No allocation

nums = NULL              No valid array
```

The program then executes:

```c
nums[0] = 42;
```

This attempts to write through a NULL pointer.

### Observed Result

```text
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
zsh: segmentation fault  ./crash_example
```

**Result:** Undefined behavior caused by NULL pointer dereferencing, observed as a segmentation fault.

## 6. AI Analysis Review and Corrections

AI-generated memory diagrams are useful for visualizing pointers and allocations, but their assumptions must be verified against the source code and runtime output.

### AI Mistake 1: Freed Memory Contains Zero

**Incorrect assumption:** Because