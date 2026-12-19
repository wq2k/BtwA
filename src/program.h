#ifndef BTWA_PROGRAM_H
#define BTWA_PROGRAM_H

#include <stddef.h>

typedef struct {
    char *code;
    size_t *jump;
    int *line;
    int *column;
    size_t length;
} Program;

/* Load, filter, validate brackets, and build jumps. Prints any error. */
int program_load(const char *path, Program *program);
void program_free(Program *program);

#endif
