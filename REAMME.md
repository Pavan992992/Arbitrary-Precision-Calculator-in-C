# Arbitrary Precision Calculator (APC) in C

## Project Overview

The Arbitrary Precision Calculator (APC) is a C-based application designed to perform arithmetic operations on large integers that exceed the limits of standard C integer data types.

The project uses doubly linked lists to store and process individual digits, enabling arithmetic operations with dynamic memory allocation.

## Features

- Addition of large integers.
- Subtraction of large integers.
- Multiplication of large integers.
- Division of large integers.
- Supports numbers beyond standard integer limits.
- Uses doubly linked lists for digit storage and processing.
- Implements dynamic memory allocation and pointer manipulation.
- Includes input validation and modular programming.

## Technologies Used

- C Programming
- Data Structures
- Doubly Linked Lists
- Pointers
- Dynamic Memory Allocation
- File Handling
- GCC Compiler
- Linux / WSL

## Project Structure

- `main.c` – Main program and operation selection.
- `apc.h` – Header declarations.
- `function.c` – Supporting functions.
- `addition.c` – Addition operation.
- `subtraction.c` – Subtraction operation.
- `multiplication.c` – Multiplication operation.
- `division.c` – Division operation.
- `print_list.c` – Linked-list printing functions.

## Compilation

```bash
gcc -std=c11 -Wall -Wextra -Werror main.c function.c addition.c subtraction.c multiplication.c division.c print_list.c -o apc
```

## Execution

```bash
./apc
```

## Author

Pavan Kumar J.