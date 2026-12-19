#include "program.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t open;      /* index of the opening [, { or ? */
    size_t colon;     /* index of the ':' of a '?' (valid if has_colon) */
    int has_colon;
} Open;

static int is_command(unsigned char ch)
{
    switch (ch) {
    case '>': case '<': case '+': case '-':
    case '.': case ',': case '[': case ']':
    case '{': case '}': case '!': case '?':
    case ':': case ';': case '*': case '/':
    case '%': case '=': case '^': case '_':
    case '\'': case '"': case '|': case '&':
    case '~': case '\\':
        return 1;
    default:
        return 0;
    }
}

static char closer_of(char opener)
{
    switch (opener) {
    case '[': return ']';
    case '{': return '}';
    default:  return ';';
    }
}

void program_free(Program *program)
{
    free(program->path);
    free(program->code);
    free(program->jump);
    free(program->line);
    free(program->column);
    program->path = NULL;
    program->code = NULL;
    program->jump = NULL;
    program->line = NULL;
    program->column = NULL;
    program->length = 0;
}

/* Read the whole file in chunks. Prints only memory errors. */
static int read_file(const char *path, unsigned char **data, size_t *size,
                     int *out_of_memory)
{
    FILE *file = fopen(path, "rb");
    unsigned char *buffer = NULL;
    size_t length = 0;
    size_t capacity = 0;

    *out_of_memory = 0;
    if (file == NULL) {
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
                *out_of_memory = 1;
                return 0;
            } else {
                new_capacity = capacity * 2;
            }
            grown = realloc(buffer, new_capacity);
            if (grown == NULL) {
                free(buffer);
                fclose(file);
                *out_of_memory = 1;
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
        return 0;
    }
    fclose(file);
    *data = buffer;
    *size = length;
    return 1;
}

/* Print a block error located at command i and release everything. */
static int fail_at(Program *program, Open *stack, size_t i, const char *message)
{
    errors_bracket(program->is_import ? program->path : NULL,
                   program->line[i], program->column[i], message);
    free(stack);
    program_free(program);
    return BTWA_EXIT_BRACKET;
}

/* Wrong closer for the innermost open block, or a closer with no opener. */
static int fail_mismatch(Program *program, Open *stack, size_t top, size_t i)
{
    char message[160];
    char found = program->code[i];

    if (top == 0) {
        sprintf(message, "unmatched '%c'", found);
    } else {
        size_t open = stack[top - 1].open;
        char kind = program->code[open];

        sprintf(message,
                "mismatched '%c'; expected '%c' to close '%c' opened at "
                "line %d, column %d",
                found, closer_of(kind), kind,
                program->line[open], program->column[open]);
    }
    return fail_at(program, stack, i, message);
}

int program_load(const char *path, int is_import, Program *program)
{
    unsigned char *source = NULL;
    size_t source_size = 0;
    size_t slots;
    size_t i;
    size_t count = 0;
    size_t top = 0;
    size_t path_size;
    Open *stack;
    int out_of_memory = 0;
    int line = 1;
    int column = 1;

    program->path = NULL;
    program->is_import = is_import;
    program->code = NULL;
    program->jump = NULL;
    program->line = NULL;
    program->column = NULL;
    program->length = 0;

    if (!read_file(path, &source, &source_size, &out_of_memory)) {
        if (out_of_memory) {
            errors_memory();
            return BTWA_EXIT_USAGE;
        }
        return PROGRAM_READ_FAILED;
    }

    slots = source_size > 0 ? source_size : 1;
    if (slots > ((size_t)-1) / sizeof(Open) ||
        slots > ((size_t)-1) / sizeof(size_t) ||
        slots > ((size_t)-1) / sizeof(int)) {
        free(source);
        errors_memory();
        return BTWA_EXIT_USAGE;
    }

    path_size = strlen(path) + 1;
    program->path = malloc(path_size);
    program->code = malloc(slots);
    program->jump = malloc(slots * sizeof(*program->jump));
    program->line = malloc(slots * sizeof(*program->line));
    program->column = malloc(slots * sizeof(*program->column));
    stack = malloc(slots * sizeof(*stack));
    if (program->path == NULL || program->code == NULL ||
        program->jump == NULL || program->line == NULL ||
        program->column == NULL || stack == NULL) {
        free(source);
        free(stack);
        program_free(program);
        errors_memory();
        return BTWA_EXIT_USAGE;
    }
    memcpy(program->path, path, path_size);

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

    /* Check block balance and link each block before execution starts. */
    for (i = 0; i < count; i++) {
        program->jump[i] = 0;
    }
    for (i = 0; i < count; i++) {
        char ch = program->code[i];

        if (ch == '[' || ch == '{' || ch == '?') {
            stack[top].open = i;
            stack[top].colon = 0;
            stack[top].has_colon = 0;
            top++;
        } else if (ch == ']' || ch == '}') {
            char opener = (ch == ']') ? '[' : '{';
            size_t open;

            if (top == 0 || program->code[stack[top - 1].open] != opener) {
                return fail_mismatch(program, stack, top, i);
            }
            top--;
            open = stack[top].open;
            program->jump[i] = open;
            program->jump[open] = i;
        } else if (ch == ':') {
            if (top == 0 || program->code[stack[top - 1].open] != '?') {
                return fail_at(program, stack, i,
                               "misplaced ':'; ':' must belong to the "
                               "nearest open '?'");
            }
            if (stack[top - 1].has_colon) {
                char message[120];
                size_t open = stack[top - 1].open;

                sprintf(message,
                        "duplicate ':' for '?' opened at line %d, column %d",
                        program->line[open], program->column[open]);
                return fail_at(program, stack, i, message);
            }
            stack[top - 1].has_colon = 1;
            stack[top - 1].colon = i;
            program->jump[stack[top - 1].open] = i + 1;
        } else if (ch == ';') {
            if (top == 0 || program->code[stack[top - 1].open] != '?') {
                return fail_mismatch(program, stack, top, i);
            }
            top--;
            if (stack[top].has_colon) {
                program->jump[stack[top].colon] = i + 1;
            } else {
                program->jump[stack[top].open] = i + 1;
            }
        }
    }
    if (top > 0) {
        size_t open = stack[top - 1].open;
        char kind = program->code[open];
        char message[40];

        sprintf(message, "missing '%c' for '%c'", closer_of(kind), kind);
        return fail_at(program, stack, open, message);
    }

    free(stack);
    return BTWA_EXIT_OK;
}
