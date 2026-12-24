# Time-Travel Computer

A tiny virtual computer written in C. It runs a small program step by step,
and it can also go **back in time**: every step can be undone. This makes it
easy to find the exact step where a program goes wrong.

![Running a program with a bug and stepping back to find it](demo.gif)

The program in the picture should calculate (2 + 3) * 4 = 20, but the result
is 24. Going back shows the mistake: step 3 is `MUL`, but it should be `ADD`.

## Build and run

You only need a C compiler.

```bash
gcc -Wall -Wextra main.c -o computer
./computer demo.txt
```

## Commands

| Key | Action              |
|-----|---------------------|
| `n` | run the next step   |
| `b` | go back one step    |
| `r` | run to the end      |
| `q` | quit                |

You can type several commands on one line: `nnnb` runs three steps and goes back one.

## Write your own program

Write one instruction per line in a text file.

| Instruction | What it does                                                          |
|-------------|-----------------------------------------------------------------------|
| `PUSH 5`    | puts the number 5 on the stack                                        |
| `ADD`       | replaces the top two numbers with their sum                           |
| `SUB`       | replaces the top two numbers with their difference (lower minus top)  |
| `MUL`       | replaces the top two numbers with their product                       |
| `JNZ 2`     | jumps to instruction 2 if the top number is not zero                  |
| `PRINT`     | shows the top number                                                  |
| `HALT`      | stops the program                                                     |

`JNZ` makes loops possible. This program counts down from 5 to 0:

```
PUSH 5
PRINT
PUSH 1
SUB
JNZ 2
PRINT
HALT
```

Example programs:

- `demo.txt` calculates (5 + 3) * 2
- `programs/countdown.txt` counts down from 5 to 0
- `programs/find_the_bug.txt` has a mistake. Can you find it?

## How going back in time works

Before each step, the computer saves a snapshot of its complete state (the
stack, the position in the program and the step counter) in an array. Going
back copies the last snapshot over the current state. This works for every
instruction, because nothing has to be calculated backwards.

The price is memory: every step needs one snapshot, so the history is limited
to 1000 steps. The stack holds up to 16 numbers.

## What I learned

- how a stack works, and how a computer runs a program one instruction at a time
- grouping data with `struct`, and copying a whole `struct` with `=`
- why arrays start at 0, and how to avoid off-by-one errors
- reading a text file line by line and comparing words with `strcmp`
- finding a bug by checking the state after every step

## AI support

I wrote key parts of the logic step by step. The base code, edits and fixes were
made with AI.
