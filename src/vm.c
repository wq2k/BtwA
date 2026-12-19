#include "vm.h"
#include "errors.h"

#include <stdio.h>

#define TAPE_SIZE 30000

static int runtime_failure(const Program *program, size_t pc,
                           const char *message)
{
    fflush(stdout);
    errors_runtime(program->line[pc], program->column[pc], message);
    return BTWA_EXIT_RUNTIME;
}

int vm_run(const Program *program)
{
    unsigned char tape[TAPE_SIZE] = {0};
    size_t pointer = 0;
    size_t pc = 0;

    while (pc < program->length) {
        switch (program->code[pc]) {
        case '>':
            if (pointer == TAPE_SIZE - 1) {
                return runtime_failure(program, pc,
                                       "pointer moved past cell 29999");
            }
            pointer++;
            pc++;
            break;
        case '<':
            if (pointer == 0) {
                return runtime_failure(program, pc,
                                       "pointer moved before cell 0");
            }
            pointer--;
            pc++;
            break;
        case '+':
            tape[pointer]++;
            pc++;
            break;
        case '-':
            tape[pointer]--;
            pc++;
            break;
        case '.':
            putchar(tape[pointer]);
            pc++;
            break;
        case ',': {
            int ch;

            fflush(stdout);
            ch = getchar();
            tape[pointer] = (unsigned char)((ch == EOF) ? 0 : ch);
            pc++;
            break;
        }
        case '[':
            if (tape[pointer] == 0) {
                pc = program->jump[pc] + 1;
            } else {
                pc++;
            }
            break;
        case ']':
            if (tape[pointer] != 0) {
                pc = program->jump[pc];
            } else {
                pc++;
            }
            break;
        default:
            pc++;
            break;
        }
    }

    fflush(stdout);
    return BTWA_EXIT_OK;
}
