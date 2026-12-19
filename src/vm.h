#ifndef BTWA_VM_H
#define BTWA_VM_H

#include "program.h"

/* Execute a validated program. Returns a BTWA_EXIT_* status. */
int vm_run(const Program *program);

#endif
