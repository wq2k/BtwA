#ifndef BTWA_VM_H
#define BTWA_VM_H

#include "program.h"

/*
 * Run a loaded program (it is not freed here).
 * Returns BTWA_EXIT_OK, or a BTWA_EXIT_* status after printing the error.
 */
int vm_run(const Program *main_program);

#endif
