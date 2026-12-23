/*
 * Time-Travel Computer
 * Version 2: a tiny computer that can also go back in time.
 *
 * Compile: gcc -Wall -Wextra main.c -o computer
 * Run:     ./computer
 */
#include <stdio.h>

#define STACK_SIZE 16
#define HISTORY_SIZE 100
#define INPUT_SIZE 32

/* The instructions our computer understands. */
typedef enum {
    OP_PUSH,  /* put a number on top of the stack */
    OP_ADD,   /* take the top two numbers, put their sum back */
    OP_MUL,   /* take the top two numbers, put their product back */
    OP_PRINT, /* show the top number */
    OP_HALT   /* stop the computer */
} OpCode;

/* One instruction, for example: PUSH 5 */
typedef struct {
    OpCode op;
    int value; /* only used by PUSH */
} Instruction;

/* The complete state of the computer. */
typedef struct {
    int stack[STACK_SIZE];
    int count;   /* how many numbers are on the stack */
    int pc;      /* program counter: index of the next instruction */
    int running; /* 1 = running, 0 = stopped */
} Computer;

static void stop_with_error(Computer *c, const char *message)
{
    printf("ERROR: %s\n", message);
    c->running = 0;
}

static void push(Computer *c, int number)
{
    if (c->count == STACK_SIZE) {
        stop_with_error(c, "stack is full");
        return;
    }
    c->stack[c->count] = number;
    c->count++;
}

static int pop(Computer *c)
{
    if (c->count == 0) {
        stop_with_error(c, "stack is empty");
        return 0;
    }
    c->count--;
    return c->stack[c->count];
}

/* Execute exactly one instruction. */
static void step(Computer *c, const Instruction *program)
{
    Instruction current = program[c->pc];
    c->pc++;

    switch (current.op) {
    case OP_PUSH:
        push(c, current.value);
        break;

    case OP_ADD: {
        int first = pop(c);
        int second = pop(c);
        push(c, first + second);
        break;
    }

    case OP_MUL: {
        int first = pop(c);
        int second = pop(c);
        push(c, first * second);
        break;
    }

    case OP_PRINT:
        if (c->count == 0) {
            stop_with_error(c, "nothing to print");
        } else {
            printf("OUTPUT: %d\n", c->stack[c->count - 1]);
        }
        break;

    case OP_HALT:
        c->running = 0;
        break;
    }
}

static void show_stack(const Computer *c)
{
    printf("step %d, stack: [", c->pc);
    for (int i = 0; i < c->count; i++) {
        printf(" %d", c->stack[i]);
    }
    printf(" ]\n");
}

int main(void)
{
    /* This program calculates (5 + 3) * 2. */
    const Instruction program[] = {
        { OP_PUSH, 5 },
        { OP_PUSH, 3 },
        { OP_ADD, 0 },
        { OP_PUSH, 2 },
        { OP_MUL, 0 },
        { OP_PRINT, 0 },
        { OP_HALT, 0 }
    };

    Computer computer = { .running = 1 };
    Computer history[HISTORY_SIZE]; /* places for snapshots */
    int saved = 0;                  /* how many snapshots we have */
    char input[INPUT_SIZE];

    printf("n = next step, b = back in time, q = quit\n");
    show_stack(&computer);

    int open = 1; /* 1 = keep asking for commands, 0 = quit */

    while (open) {
        printf("> ");
        if (fgets(input, sizeof input, stdin) == NULL) {
            break;
        }

        /* One line can hold many commands, for example: nnnb */
        for (int i = 0; input[i] != '\n' && input[i] != '\0' && open; i++) {
            char command = input[i];

            if (command == 'n') {
                if (!computer.running) {
                    printf("The program is finished. Try b.\n");
                } else if (saved == HISTORY_SIZE) {
                    printf("The history is full. Try b.\n");
                } else {
                    history[saved] = computer; /* take a snapshot */
                    saved++;                   /* next empty place */
                    step(&computer, program);
                    show_stack(&computer);
                }
            } else if (command == 'b') {
                if (saved == 0) {
                    printf("This is the beginning of time.\n");
                } else {
                    saved--;                   /* go to the last snapshot */
                    computer = history[saved]; /* restore it */
                    show_stack(&computer);
                }
            } else if (command == 'q') {
                open = 0;
            } else if (command != ' ') {
                printf("Please type n, b or q.\n");
                break; /* ignore the rest of this line */
            }
        }
    }

    return 0;
}
