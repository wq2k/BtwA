#include "errors.h"
#include "program.h"
#include "vm.h"

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <stdio.h>

/* Keep stdin, stdout, and stderr byte-exact on Windows, including early errors. */
static void configure_standard_streams(void)
{
    (void)_setmode(_fileno(stdin), _O_BINARY);
    (void)_setmode(_fileno(stdout), _O_BINARY);
    (void)_setmode(_fileno(stderr), _O_BINARY);
}
#endif

int main(int argc, char **argv)
{
    Program program;
    int status;

#ifdef _WIN32
    configure_standard_streams();
#endif

    if (argc != 2) {
        errors_usage(argc > 0 ? argv[0] : "btwa");
        return BTWA_EXIT_USAGE;
    }

    status = program_load(argv[1], 0, &program);
    if (status == PROGRAM_READ_FAILED) {
        errors_file(argv[1]);
        return BTWA_EXIT_USAGE;
    }
    if (status != BTWA_EXIT_OK) {
        return status;
    }

    status = vm_run(&program);
    program_free(&program);
    return status;
}
