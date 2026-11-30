# Valgrind & AI Memory Tracer — Analysis Report

## 1. Objective

This report analyzes memory behavior in four C programs using Valgrind Memcheck 3.22.0 on Ubuntu 24.04 (ARM64).

The analysis connects runtime diagnostics to specific memory objects, allocation and deallocation operations, and the memory maps from Task 1.

The programs were analyzed without modifying their original source code.

## 2. Compilation and Testing

The programs were compiled with GCC using debugging symbols (`-g`).

The original `make re` command failed while compiling `aliasing_example.c` because GCC detected use-after-free warnings and `-Werror` treated them as errors.

To preserve the intentional bug for runtime analysis, the program was compiled using `-Wno-error=use-after-free`, allowing the warnings without changing the source code.

Valgrind was executed with:

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program_name
```

## 3. Stack Example — `stack_example.c`

### Valgrind Results

```text
in use at exit: 0 bytes in 0 blocks
total heap usage: 1 allocs, 1 frees, 1,024 bytes allocated
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

### Analysis

The program creates recursive stack frames through `walk_stack(0, 3)`.

Each call has its own `marker` variable, while `dump_frame()` temporarily creates `local_int`, `local_buf`, and `p_local`.

The pointer `p_local` refers to `local_int` within the same active function call. It does not escape its lifetime.

All stack frames return normally, and Valgrind reports no invalid memory accesses or memory leaks.

The 1,024-byte heap allocation reported in the summary was released before program termination.

**Classification:** No memory errors detected.

## 4. Heap Example — `heap_example.c`

### Valgrind Results

```text
6 bytes in 1 blocks are definitely lost
at person_new (heap_example.c:21)
by main (heap_example.c:51)

definitely lost: 6 bytes in 1 blocks
ERROR SUMMARY: 1 errors from 1 contexts
```

### Memory Object

The lost allocation is the dynamically allocated character array containing `"Alice"`.

The string requires six bytes: five characters plus the null terminator.

### Root Cause

The function `person_new()` allocates two separate memory blocks for each person:

1. A `Person` structure.
2. A character array for the name.

Bob's name and structure are both freed.

However, `person_free_partial(alice)` releases only Alice's structure and does not release `alice->name`.

When the structure is freed, the program loses the pointer needed to release the name allocation.

### Memory Lifetime

```text
Before cleanup:

Stack                  Heap
alice ---------------> Person
                         |
                         +----> "Alice" (6 bytes)

After partial cleanup:

Person structure: FREED
Alice's name: ALLOCATED but unreachable
```

**Classification:** Definitely lost memory — leak due to lost ownership.

**Correction:** Free `alice->name` before freeing `alice`. This correction is explanatory; the original source was not changed.

## 5. Aliasing Example — `aliasing_example.c`

### Valgrind Results

```text
Invalid read of size 4
at main (aliasing_example.c:42)

Invalid write of size 4
at main (aliasing_example.c:44)

Invalid read of size 4
at main (aliasing_example.c:45)

All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 3 errors from 3 contexts
```

### Memory Object

The object is a dynamically allocated array containing five integers:

```text
[0, 11, 22, 33, 44]
```

The array occupies 20 bytes.

### Root Cause

The program creates two pointer aliases:

```c
b = a;
```

Both pointers refer to the same heap allocation.

When the program executes:

```c
free(a);
```

the array's lifetime ends. Both `a` and `b` become dangling pointers.

### Warning 1 — Invalid Read

**Location:** `aliasing_example.c:42`

```c
printf("  reading b[2]=%d\n", b[2]);
```

The program reads four bytes at offset 8 inside the freed 20-byte allocation.

**Classification:** Use-after-free (invalid read).

### Warning 2 — Invalid Write

**Location:** `aliasing_example.c:44`

```c
b[3] = 1234;
```

The program writes four bytes at offset 12 inside the freed allocation.

**Classification:** Use-after-free (invalid write).

### Warning 3 — Invalid Read

**Location:** `aliasing_example.c:45`

```c
printf("  wrote b[3]=%d\n", b[3]);
```

The program reads the previously written value through the dangling pointer.

**Classification:** Use-after-free (invalid read).

### Memory Map

```text
Before free(a):

a -----+
       +----> Heap array [0, 11, 22, 33, 44]
b -----+

After free(a):

a -----+
       +----> FREED ALLOCATION
b -----+      (invalid to access)
```

Valgrind reported no memory leaks because the array was freed. However, subsequent accesses violated its lifetime.

The program printed `b[2]=22` during this Valgrind run, but the value is not guaranteed because reading freed memory is undefined behavior.

## 6. Crash Example — `crash_example.c`

### Valgrind Results

```text
Invalid write of size 4
at main (crash_example.c:32)

Address 0x0 is not stack'd, malloc'd or (recently) free'd

Process terminating with signal 11 (SIGSEGV)

still reachable: 1,024 bytes in 1 blocks
ERROR SUMMARY: 1 errors from 1 contexts
```

### Memory Object

The intended object is an integer array, but no array allocation actually occurs.

### Root Cause

The program initializes:

```c
int n = 0;
```

Then calls:

```c
nums = allocate_numbers(n);
```

Because `n <= 0`, the function returns `NULL`.

The following statement attempts to write through the null pointer:

```c
nums[0] = 42;
```

### Memory Map

```text
Stack                    Heap

n = 0                    No integer array allocated
nums = NULL              No valid target object
```

### Lifetime and Access Analysis

This is not use-after-free because the intended array was never allocated.

Instead, it is a NULL pointer dereference resulting in an invalid write to address `0x0`.

The observed execution terminated with a segmentation fault.

### Still-Reachable Memory

Valgrind also reported 1,024 bytes as still reachable.

The allocation trace points to C standard library output buffering, through `_IO_file_doallocate` and `puts`.

Because the process terminated abnormally, the buffer remained allocated at termination.

This is not classified as definitely lost memory and is not evidence of a lost-ownership leak in the application's integer-array logic.

**Classification:** NULL pointer dereference — invalid write and SIGSEGV.

## 7. AI Interpretation Review

AI explanations were checked against the source code, the Task 1 memory maps, and the actual Valgrind output.

### Incorrect or Incomplete Interpretation: Reachable Memory as a Definite Leak

An overly broad interpretation is that every allocation remaining at program termination represents a memory leak caused by the application.

This interpretation is incorrect for the `crash_example` result.

Valgrind reported:

```text
definitely lost: 0 bytes
still reachable: 1,024 bytes
```

The allocation trace shows that the reachable memory belongs to the standard library's output buffering, not to the integer array.

The actual application error is the invalid write through `nums == NULL`.

**Corrected interpretation:** `still reachable` means Valgrind can still find a pointer to the allocation at termination. It must not automatically be classified as `definitely lost`.

### Additional Verification: Use-After-Free Does Not Require a Memory Leak

The `aliasing_example` output reported three invalid memory accesses but no leaked blocks.

This confirms that freeing memory and accessing memory safely are separate requirements.

An allocation can be correctly released while the program still contains serious lifetime violations.

## 8. Summary

| Program | Valgrind Findings | Root Cause |
|---|---|---|
| `stack_example.c` | 0 errors | Valid stack-frame lifetimes |
| `heap_example.c` | 6 bytes definitely lost | Alice's name allocation not freed |
| `aliasing_example.c` | 2 invalid reads, 1 invalid write | Use