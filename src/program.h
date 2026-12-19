#ifndef BTWA_PROGRAM_H
#define BTWA_PROGRAM_H

#include <stddef.h>

/* Returned by program_load when the file cannot be opened or read. */
#define PROGRAM_READ_FAILED (-1)

/*
 * A loaded program: only the command characters are kept, each with the
 * line and column where it was written.
 *
 * jump[] links the block commands (every value is an index into code[]):
 *   [  index of the matching ]        ]  index of the matching [
 *   {  index of the matching }        }  index of the matching {
 *   ?  where to continue when the cell is 0
 *      (just after ':' when there is one, otherwise just after ';')
 *   :  where to continue after the true branch (just after ';')
 */
typedef struct {
    char *path;
    int is_import;
    char *code;
    size_t *jump;
    int *line;
    int *column;
    size_t length;
} Program;

/*
 * Load, filter, validate blocks, and build jumps.
 * Returns BTWA_EXIT_OK on success, PROGRAM_READ_FAILED (nothing printed) when
 * the file cannot be read, or a BTWA_EXIT_* status after printing the error.
 * On any failure the program holds no memory.
 */
int program_load(const char *path, int is_import, Program *program);
void program_free(Program *program);

#endif
