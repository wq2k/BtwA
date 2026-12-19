#include "program.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>

static int is_command(unsigned char ch)
{
    switch (ch) {
    case '>': case '<': case '+': case '-':
    case '.': case ',': case '[': case ']':
        return 1;
    default:
        return 0;
    }
}

void program_free(Program *program)
{
    free(program->code);
    free(program->jump);
    free(program->line);
    free(program->column);
    program->code = NULL;
    program->jump = NULL;
    program->line = NULL;
    program->column = NULL;
    program->length = 0;
}

/* Read the whole file in chunks. Prints its own error and returns 0 on failure. */
static int read_file(const char *path, unsigned char **data, size_t *size)
{
    FILE *file = fopen(path, "rb");
    unsigned char *buffer = NULL;
    size_t length = 0;
    size_t capacity = 0;

    if (file == NULL) {
        errors_file(path);
        return 0;
    }

    for (;;) {
        size_t got;

        if (length == capacity) {
            size_t new_capacity;
            unsigned char *grown;

            if (capacity == 0) {
                new_capacity = 4096;
            } else if (capacity > ((size_t)-1) / 2) {
                free(buffer);
                fclose(file);
                errors_memory();
                return 0;
            } else {
                new_capacity = capacity * 2;
            }
            grown = realloc(buffer, new_capacity);
            if (grown == NULL) {
                free(buffer);
                fclose(file);
                errors_memory();
                return 0;
            }
            buffer = grown;
            capacity = new_capacity;
        }

        got = fread(buffer + length, 1, capacity - length, file);
        length += got;
        if (got == 0) {
            break;
        }
    }

    if (ferror(file)) {
        free(buffer);
        fclose(file);
        errors_file(path);
        return 0;
    }
    fclose(file);
    *data = buffer;
    *size = length;
    return 1;
}

int program_load(const char *path, Program *program)
{
    unsigned char *source = NULL;
    size_t source_size = 0;
    size_t slots;
    size_t i;
    size_t count = 0;
    size_t top = 0;
    size_t *stack;
    int line = 1;
    int column = 1;

    program->code = NULL;
    program->jump = NULL;
    program->line = NULL;
    program->column = NULL;
    program->length = 0;

    if (!read_file(path, &source, &source_size)) {
        return BTWA_EXIT_USAGE;
    }

    slots = source_size > 0 ? source_size : 1;
    if (slots > ((size_t)-1) / sizeof(size_t) ||
        slots > ((size_t)-1) / sizeof(int)) {
        free(source);
        errors_memory();
        return BTWA_EXIT_USAGE;
    }

    program->code = malloc(slots);
    program->jump = malloc(slots * sizeof(*program->jump));
    program->line = malloc(slots * sizeof(*program->line));
    program->column = malloc(slots * sizeof(*program->column));
    stack = malloc(slots * sizeof(*stack));
    if (program->code == NULL || program->jump == NULL ||
        program->line == NULL || program->column == NULL || stack == NULL) {
        free(source);
        free(stack);
        program_free(program);
        errors_memory();
        return BTWA_EXIT_USAGE;
    }

    /* Keep only commands; remember where every command came from. */
    for (i = 0; i < source_size; i++) {
        unsigned char ch = source[i];

        if (is_command(ch)) {
            program->code[count] = (char)ch;
            program->line[count] = line;
            program->column[count] = column;
            count++;
        }
        if (ch == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
    }
    free(source);
    program->length = count;

    /* Check bracket balance and link each pair before execution starts. */
    for (i = 0; i < count; i++) {
        program->jump[i] = 0;
    }
    for (i = 0; i < count; i++) {
        if (program->code[i] == '[') {
            stack[top++] = i;
        } else if (program->code[i] == ']') {
            if (top == 0) {
                errors_bracket(program->line[i], program->column[i],
                               "unmatched ']'");
                free(stack);
                program_free(program);
                return BTWA_EXIT_BRACKET;
            }
            top--;
            program->jump[i] = stack[top];
            program->jump[stack[top]] = i;
        }
    }
    if (top > 0) {
        size_t open = stack[top - 1];

        errors_bracket(program->line[open], program->column[open],
                       "missing ']' for '['");
        free(stack);
        program_free(program);
        return BTWA_EXIT_BRACKET;
    }

    free(stack);
    return BTWA_EXIT_OK;
}
