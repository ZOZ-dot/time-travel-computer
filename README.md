# Time-Travel Computer

A tiny virtual computer written in C. It runs a small program step by step,
and it can also go **back in time**: every step can be undone.

Before each step, the computer saves a snapshot of its complete state.
Going back means restoring the last snapshot.

## Build and run

```bash
gcc -Wall -Wextra main.c -o computer
./computer
```

## Commands

| Key | Action               |
|-----|----------------------|
| `n` | run the next step    |
| `b` | go back one step     |
| `q` | quit                 |

You can type several commands on one line: `nnnb` runs three steps and goes back one.

## Example

The built-in program calculates (5 + 3) * 2:

```
> n
step 2, stack: [ 5 3 ]
> n
step 3, stack: [ 8 ]
> b
step 2, stack: [ 5 3 ]
```

## Instructions

| Instruction | What it does                                     |
|-------------|--------------------------------------------------|
| `PUSH`      | puts a number on the stack                       |
| `ADD`       | replaces the top two numbers with their sum      |
| `MUL`       | replaces the top two numbers with their product  |
| `PRINT`     | shows the top number                             |
| `HALT`      | stops the program                                |

This project is still growing.
