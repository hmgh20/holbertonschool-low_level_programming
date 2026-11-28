# C - Variadic Functions

## Description

This project is part of the Holberton School Low-Level Programming curriculum.

The project focuses on **variadic functions in C**, which allow functions to accept a variable number of arguments using the `<stdarg.h>` library.

## Learning Objectives

- Understand what variadic functions are.
- Learn how to use `va_start`, `va_arg`, and `va_end`.
- Understand the purpose of `va_list`.
- Create functions that accept a variable number of arguments.
- Apply variadic functions to perform arithmetic operations.

## Requirements

- Language: C
- Compiler: GCC
- Compilation flags: `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code must follow the Betty coding style.
- All functions must be documented.

## Project Structure

**Directory:** `variadic_functions/`

| File | Description |
|---|---|
| `0-sum_them_all.c` | Returns the sum of all its parameters. |
| `variadic_functions.h` | Contains function prototypes and include guards. |
| `README.md` | Project documentation. |

## Tasks

### 0. Beauty is Variable, Ugliness is Constant

Write a function that returns the sum of all its parameters.

**Prototype:**

```c
int sum_them_all(const unsigned int n, ...);
```

**Parameters:**

- `n`: Number of integers to sum.
- `...`: Variable number of integer arguments.

**Return Value:**

- Returns the sum of all integer arguments.
- Returns `0` if `n` is `0`.

## Compilation

Compile the program using:

```bash
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-sum_them_all.c -o a
```

Run the executable:

```bash
./a
```

## Expected Output

```text
1122
500
```

## Concepts Used

- Variadic functions
- Function parameters
- `stdarg.h`
- `va_list`
- `va_start()`
- `va_arg()`
- `va_end()`
- Loops and integer arithmetic

## Repository

**GitHub Repository:** `holbertonschool-low_level_programming`

**Directory:** `variadic_functions`

## Author

Heba Alghamdi
