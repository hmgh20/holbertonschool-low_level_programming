# C - Function Pointers

## Description

This project is part of the Holberton School Low-Level Programming curriculum. It focuses on understanding and using function pointers in C.

Function pointers allow functions to be passed as arguments to other functions, making programs more flexible and reusable.

## Learning Objectives

- Understand what function pointers are.
- Learn how to declare and use function pointers.
- Pass functions as arguments to other functions.
- Understand how function pointers work in memory.
- Use callback functions in C.

## Requirements

- Language: C
- Compiler: GCC
- Compilation flags: `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code should follow the Betty coding style.
- All functions must be documented.

## Project Structure

**Directory:** `function_pointers/`

| File | Description |
|---|---|
| `0-print_name.c` | Prints a name using a function pointer. |
| `function_pointers.h` | Contains function prototypes and include guards. |
| `README.md` | Project documentation. |

## Tasks

### 0. What's My Name

Write a function that prints a name using a function pointer.

**Prototype:**

```c
void print_name(char *name, void (*f)(char *));
```

The function accepts two parameters:

- `name`: A pointer to the name to print.
- `f`: A pointer to a function responsible for printing the name.

The function checks for NULL pointers before calling the provided function.

## Compilation

Compile the project with a test file:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 0-main.c 0-print_name.c -o a
```

Run the executable:

```bash
./a
```

## Expected Output

```text
Hello, my name is Bob
Hello, my uppercase name is BOB DYLAN
```

## Repository

**GitHub Repository:** `holbertonschool-low_level_programming`

**Directory:** `function_pointers`

## Author

Heba Alghamdi
