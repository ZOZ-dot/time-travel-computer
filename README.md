# Time-Travel Computer

A tiny virtual computer written in C. It runs a small program step by step,
and it can also go **back in time**: every step can be undone.

Before each step, the computer saves a snapshot of its complete state.
Going back means restoring the last snapshot.

## Build and run

```bash
gcc -Wall -Wextra main.c -o computer
./computer demo.txt
```

## Commands

| Key | Action               |
|-----|----------------------|
| `n` | run the next step    |
| `b` | go back one step     |
| `q` | quit                 |

You can type several commands on one line: `nnnb` runs three steps and goes back one.

## Example

`demo.txt` calculates (5 + 3) * 2:

```
> n
step 2: PUSH 3   stack: [ 5 3 ]
> n
step 3: ADD      stack: [ 8 ]
> b
step 2: PUSH 3   stack: [ 5 3 ]
```

## Instructions

Write your own program in a text file, with one instruction per line.
Only `PUSH` needs a number, for example `PUSH 5`.

| Instruction | What it does                                     |
|-------------|--------------------------------------------------|
| `PUSH`      | puts a number on the stack                       |
| `ADD`       | replaces the top two numbers with their sum      |
| `SUB`       | subtracts the top number from the one below it   |
| `MUL`       | replaces the top two numbers with their product  |
| `PRINT`     | shows the top number                             |
| `HALT`      | stops the program                                |

This project is still growing.
