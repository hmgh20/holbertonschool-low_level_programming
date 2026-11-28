# C - argc, argv

## Description

This project is part of the Holberton School Low-Level Programming curriculum.

It focuses on understanding how to use command-line arguments in C programs through `argc` and `argv`.

## Learning Objectives

- Understand how to use arguments passed to a C program.
- Learn the difference between `argc` and `argv`.
- Access command-line arguments using `argv`.
- Understand how program names are stored in `argv[0]`.
- Compile and execute C programs with command-line arguments.

## Requirements

- Language: C
- Compiler: GCC
- Compilation flags: `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Code must follow the Betty coding style.
- All functions must be documented.

## Project Structure

**Directory:** `argc_argv/`

| File | Description |
|---|---|
| `0-whatsmyname.c` | Prints the program's name, including its path. |
| `README.md` | Project documentation. |

## Tasks

### 0. It Ain't What They Call You, It's What You Answer To

Write a program that prints its name, followed by a new line.

The program uses `argv[0]` to retrieve its name.

If the executable is renamed, the program prints the new name without requiring recompilation.

The path before the program name must not be removed.

## Compilation

```bash
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-whatsmyname.c -o mynameis
```

## Usage

Run the program:

```bash
./mynameis
```

**Output:**

```text
./mynameis
```

Rename the executable:

```bash
mv mynameis mynewnameis
./mynewnameis
```

**Output:**

```text
./mynewnameis
```

## Key Concepts

- `argc`: Number of command-line arguments, including the program name.
- `argv`: Array of command-line argument strings.
- `argv[0]`: Program name or path used to invoke the program.
- `printf()`: Prints formatted output.

## Repository

**GitHub Repository:** `holbertonschool-low_level_programming`

**Directory:** `argc_argv`

## Author

Heba Alghamdi
