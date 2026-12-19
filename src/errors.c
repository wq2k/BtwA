#include "errors.h"

#include <stdio.h>

void errors_usage(const char *program_name)
{
    fprintf(stderr, "usage: %s file.bw8\n", program_name);
}

void errors_file(const char *path)
{
    fprintf(stderr, "btwa: cannot read file '%s'\n", path);
}

void errors_memory(void)
{
    fprintf(stderr, "btwa: out of memory\n");
}

void errors_bracket(const char *file, int line, int column,
                    const char *message)
{
    if (file == NULL) {
        fprintf(stderr, "btwa: bracket error at line %d, column %d: %s\n",
                line, column, message);
    } else {
        fprintf(stderr,
                "btwa: bracket error in '%s' at line %d, column %d: %s\n",
                file, line, column, message);
    }
}

void errors_runtime(const char *file, int line, int column,
                    const char *message)
{
    if (file == NULL) {
        fprintf(stderr, "btwa: runtime error at line %d, column %d: %s\n",
                line, column, message);
    } else {
        fprintf(stderr,
                "btwa: runtime error in '%s' at line %d, column %d: %s\n",
                file, line, column, message);
    }
}

void errors_import(const char *file, int line, int column, const char *name)
{
    if (file == NULL) {
        fprintf(stderr,
                "btwa: cannot read import file '%s' (requested at line %d, "
                "column %d)\n",
                name, line, column);
    } else {
        fprintf(stderr,
                "btwa: cannot read import file '%s' (requested in '%s' at "
                "line %d, column %d)\n",
                name, file, line, column);
    }
}
