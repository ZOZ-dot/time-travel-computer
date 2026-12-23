/*
 * Time-Travel Computer
 * Version 3: reads its program from a text file.
 *
 * Compile: gcc -Wall -Wextra main.c -o computer
 * Run:     ./computer demo.txt
 */
#include <stdio.h>
#include <string.h>

#define STACK_SIZE 16
#define HISTORY_SIZE 100
#define INPUT_SIZE 32
#define PROGRAM_SIZE 100
#define LINE_SIZE 80
#define WORD_SIZE 16

/* The instructions our computer understands. */
typedef enum {
    OP_PUSH,  /* put a number on top of the stack */
    OP_ADD,   /* take the top two numbers, put their sum back */
    OP_SUB,   /* take the top two numbers, put their difference back */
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
static void step(Computer *c, const Instruction *program, int length)
{
    if (c->pc >= length) {
        stop_with_error(c, "the program has no HALT");
        return;
    }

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

    case OP_SUB: {
        int first = pop(c);
        int second = pop(c);
        push(c, second - first); /* the order matters: 10 - 4 is not 4 - 10 */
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

static const char *op_name(OpCode op)
{
    switch (op) {
    case OP_PUSH:  return "PUSH";
    case OP_ADD:   return "ADD";
    case OP_SUB:   return "SUB";
    case OP_MUL:   return "MUL";
    case OP_PRINT: return "PRINT";
    case OP_HALT:  return "HALT";
    }
    return "?";
}

/* Show the last executed instruction and the stack after it. */
static void show_state(const Computer *c, const Instruction *program)
{
    int step_number = c->pc;
    char text[LINE_SIZE] = "start";

    if (step_number > 0) {
        /* Steps count from 1, but the array counts from 0. */
        Instruction last = program[step_number - 1];

        if (last.op == OP_PUSH) {
            snprintf(text, sizeof text, "%s %d", op_name(last.op), last.value);
        } else {
            snprintf(text, sizeof text, "%s", op_name(last.op));
        }
    }

    printf("step %d: %-8s stack: [", step_number, text);
    for (int i = 0; i < c->count; i++) {
        printf(" %d", c->stack[i]);
    }
    printf(" ]\n");
}

/* Translate a word into an OpCode. Returns 1 if the word is known, else 0. */
static int find_op(const char *word, OpCode *op)
{
    if (strcmp(word, "PUSH") == 0) {
        *op = OP_PUSH;
    } else if (strcmp(word, "ADD") == 0) {
        *op = OP_ADD;
    } else if (strcmp(word, "SUB") == 0) {
        *op = OP_SUB;
    } else if (strcmp(word, "MUL") == 0) {
        *op = OP_MUL;
    } else if (strcmp(word, "PRINT") == 0) {
        *op = OP_PRINT;
    } else if (strcmp(word, "HALT") == 0) {
        *op = OP_HALT;
    } else {
        return 0;
    }
    return 1;
}

/* Read a program from a text file. Returns its length, or -1 on error. */
static int load_program(const char *filename, Instruction *program)
{
    char line[LINE_SIZE];
    int length = 0;
    int line_number = 0;

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("ERROR: cannot open %s\n", filename);
        return -1;
    }

    while (fgets(line, sizeof line, file) != NULL) {
        char word[WORD_SIZE];
        Instruction instruction = { OP_HALT, 0 };

        line_number++;

        /* Split the line into a word and, if there is one, a number. */
        int parts = sscanf(line, "%15s %d", word, &instruction.value);
        if (parts < 1) {
            continue; /* empty line */
        }

        const char *problem = NULL;
        if (!find_op(word, &instruction.op)) {
            problem = "unknown instruction";
        } else if (instruction.op == OP_PUSH && parts != 2) {
            problem = "PUSH needs a number";
        } else if (length == PROGRAM_SIZE) {
            problem = "the program is too long";
        }

        if (problem != NULL) {
            printf("ERROR in line %d: %s\n", line_number, problem);
            fclose(file);
            return -1;
        }

        program[length] = instruction;
        length++;
    }

    fclose(file);
    return length;
}

int main(int argc, char *argv[])
{
    Instruction program[PROGRAM_SIZE];

    if (argc != 2) {
        printf("Usage: ./computer program.txt\n");
        return 1;
    }

    int length = load_program(argv[1], program);
    if (length < 0) {
        return 1;
    }

    Computer computer = { .running = 1 };
    Computer history[HISTORY_SIZE]; /* places for snapshots */
    int saved = 0;                  /* how many snapshots we have */
    char input[INPUT_SIZE];

    printf("n = next step, b = back in time, q = quit\n");
    show_state(&computer, program);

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
                    step(&computer, program, length);
                    show_state(&computer, program);
                }
            } else if (command == 'b') {
                if (saved == 0) {
                    printf("This is the beginning of time.\n");
                } else {
                    saved--;                   /* go to the last snapshot */
                    computer = history[saved]; /* restore it */
                    show_state(&computer, program);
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
