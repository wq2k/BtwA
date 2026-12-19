#include "errors.h"

#include <stdio.h>

void errors_usage(const char *program_name)
{
    fprintf(stderr, "usage: %s file.btwa\n", program_name);
}

void errors_file(const char *path)
{
    fprintf(stderr, "btwa: cannot read file '%s'\n", path);
}

void errors_memory(void)
{
    fprintf(stderr, "btwa: out of memory\n");
}

void errors_bracket(int line, int column, const char *message)
{
    fprintf(stderr, "btwa: bracket error at line %d, column %d: %s\n",
            line, column, message);
}

void errors_runtime(int line, int column, const char *message)
{
    fprintf(stderr, "btwa: runtime error at line %d, column %d: %s\n",
            line, column, message);
}
