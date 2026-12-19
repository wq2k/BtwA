#ifndef BTWA_ERRORS_H
#define BTWA_ERRORS_H

enum {
    BTWA_EXIT_OK = 0,
    BTWA_EXIT_USAGE = 1,
    BTWA_EXIT_BRACKET = 2,
    BTWA_EXIT_RUNTIME = 3
};

/*
 * "file" is NULL for the main program and the path of the imported file
 * when the problem is inside a file loaded with the \ command.
 */
void errors_usage(const char *program_name);
void errors_file(const char *path);
void errors_memory(void);
void errors_bracket(const char *file, int line, int column,
                    const char *message);
void errors_runtime(const char *file, int line, int column,
                    const char *message);
void errors_import(const char *file, int line, int column, const char *name);

#endif
