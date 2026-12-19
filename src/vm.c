#include "vm.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAPE_SIZE 30000
#define FUNCTION_COUNT 256

enum { FRAME_MAIN, FRAME_FUNCTION, FRAME_IMPORT };

/* One running piece of code: the main program, a function call, or an import. */
typedef struct {
    const Program *program;
    size_t pc;          /* next command to run */
    size_t end;         /* the frame finishes when pc reaches this index */
    size_t call_p;      /* functions: pointer at the call site */
    size_t saved;       /* position saved by ' (valid if has_saved) */
    int kind;
    int has_saved;
} Frame;

typedef struct {
    const Program *program;
    size_t start;       /* first command of the body */
    size_t end;         /* index of the closing } */
    int defined;
} Function;

typedef struct {
    unsigned char tape[TAPE_SIZE];
    size_t pointer;
    Function functions[FUNCTION_COUNT];
    unsigned char *stack;
    size_t stack_length;
    size_t stack_capacity;
    Frame *frames;
    size_t depth;
    size_t frames_capacity;
    Program **loaded;   /* imported files, kept until the program ends */
    size_t loaded_count;
    size_t loaded_capacity;
} Machine;

static int runtime_failure(const Program *program, size_t pc,
                           const char *message)
{
    fflush(stdout);
    errors_runtime(program->is_import ? program->path : NULL,
                   program->line[pc], program->column[pc], message);
    return BTWA_EXIT_RUNTIME;
}

static int memory_failure(void)
{
    fflush(stdout);
    errors_memory();
    return BTWA_EXIT_USAGE;
}

static int frame_push(Machine *vm, const Frame *frame)
{
    if (vm->depth == vm->frames_capacity) {
        size_t capacity = vm->frames_capacity ? vm->frames_capacity * 2 : 64;
        Frame *grown;

        if (capacity < vm->frames_capacity ||
            capacity > ((size_t)-1) / sizeof(Frame)) {
            return 0;
        }
        grown = realloc(vm->frames, capacity * sizeof(Frame));
        if (grown == NULL) {
            return 0;
        }
        vm->frames = grown;
        vm->frames_capacity = capacity;
    }
    vm->frames[vm->depth++] = *frame;
    return 1;
}

static int stack_push(Machine *vm, unsigned char value)
{
    if (vm->stack_length == vm->stack_capacity) {
        size_t capacity = vm->stack_capacity ? vm->stack_capacity * 2 : 256;
        unsigned char *grown;

        if (capacity < vm->stack_capacity) {
            return 0;
        }
        grown = realloc(vm->stack, capacity);
        if (grown == NULL) {
            return 0;
        }
        vm->stack = grown;
        vm->stack_capacity = capacity;
    }
    vm->stack[vm->stack_length++] = value;
    return 1;
}

static int is_separator(char ch)
{
#ifdef _WIN32
    return ch == '/' || ch == '\\';
#else
    return ch == '/';
#endif
}

static int is_absolute(const char *name)
{
    if (is_separator(name[0])) {
        return 1;
    }
#ifdef _WIN32
    if (((name[0] >= 'A' && name[0] <= 'Z') ||
         (name[0] >= 'a' && name[0] <= 'z')) && name[1] == ':') {
        return 1;
    }
#endif
    return 0;
}

/*
 * An absolute name is used as written. A relative name is resolved against
 * the directory of the file that contains the \ command, not against the
 * working directory. Returns a malloc'ed string, or NULL if out of memory.
 */
static char *resolve_import(const char *importer_path, const char *name)
{
    size_t directory = 0;
    size_t i;
    size_t name_length = strlen(name);
    char *target;

    if (!is_absolute(name)) {
        for (i = 0; importer_path[i] != '\0'; i++) {
            if (is_separator(importer_path[i])) {
                directory = i + 1;
            }
        }
    }
    target = malloc(directory + name_length + 1);
    if (target == NULL) {
        return NULL;
    }
    memcpy(target, importer_path, directory);
    memcpy(target + directory, name, name_length + 1);
    return target;
}

/*
 * Run the \ command: read the file name from the cells starting at the
 * pointer, then load (or reuse) the program. Returns BTWA_EXIT_OK and sets
 * *imported, or a failure status after printing the error.
 */
static int import_program(Machine *vm, const Program *importer, size_t pc,
                          const Program **imported)
{
    char name[TAPE_SIZE + 1];
    size_t length = 0;
    size_t i;
    char *target;
    Program *loaded;
    int status;

    /* The name ends at the first cell whose value is 0 (or at the tape end). */
    for (i = vm->pointer; i < TAPE_SIZE && vm->tape[i] != 0; i++) {
        name[length++] = (char)vm->tape[i];
    }
    name[length] = '\0';
    if (length == 0) {
        return runtime_failure(importer, pc, "cannot import an empty file name");
    }

    target = resolve_import(importer->path, name);
    if (target == NULL) {
        return memory_failure();
    }

    for (i = 0; i < vm->loaded_count; i++) {
        if (strcmp(vm->loaded[i]->path, target) == 0) {
            free(target);
            *imported = vm->loaded[i];
            return BTWA_EXIT_OK;
        }
    }

    loaded = malloc(sizeof(*loaded));
    if (loaded == NULL) {
        free(target);
        return memory_failure();
    }
    status = program_load(target, 1, loaded);
    free(target);
    if (status == PROGRAM_READ_FAILED) {
        fflush(stdout);
        errors_import(importer->is_import ? importer->path : NULL,
                      importer->line[pc], importer->column[pc], name);
        free(loaded);
        return BTWA_EXIT_USAGE;
    }
    if (status != BTWA_EXIT_OK) {
        free(loaded);
        return status;
    }

    if (vm->loaded_count == vm->loaded_capacity) {
        size_t capacity = vm->loaded_capacity ? vm->loaded_capacity * 2 : 8;
        Program **grown = NULL;

        if (capacity > vm->loaded_capacity &&
            capacity <= ((size_t)-1) / sizeof(*grown)) {
            grown = realloc(vm->loaded, capacity * sizeof(*grown));
        }
        if (grown == NULL) {
            program_free(loaded);
            free(loaded);
            return memory_failure();
        }
        vm->loaded = grown;
        vm->loaded_capacity = capacity;
    }
    vm->loaded[vm->loaded_count++] = loaded;
    *imported = loaded;
    return BTWA_EXIT_OK;
}

static void machine_release(Machine *vm)
{
    size_t i;

    for (i = 0; i < vm->loaded_count; i++) {
        program_free(vm->loaded[i]);
        free(vm->loaded[i]);
    }
    free(vm->loaded);
    free(vm->frames);
    free(vm->stack);
}

int vm_run(const Program *main_program)
{
    Machine vm;
    Frame first;
    int status = BTWA_EXIT_OK;

    memset(&vm, 0, sizeof(vm));

    memset(&first, 0, sizeof(first));
    first.program = main_program;
    first.end = main_program->length;
    first.kind = FRAME_MAIN;
    if (!frame_push(&vm, &first)) {
        status = memory_failure();
        goto done;
    }

#define FAIL(message)                                                  \
    do {                                                               \
        status = runtime_failure(program, pc, (message));              \
        goto done;                                                     \
    } while (0)
/* Commands that use cell p + 1 need that cell to exist on the tape. */
#define NEED_NEXT_CELL()                                               \
    do {                                                               \
        if (vm.pointer + 1 >= TAPE_SIZE) {                             \
            FAIL("no cell after cell 29999");                          \
        }                                                              \
    } while (0)

    while (vm.depth > 0) {
        Frame *frame = &vm.frames[vm.depth - 1];
        const Program *program = frame->program;
        size_t pc = frame->pc;
        unsigned char *cell = &vm.tape[vm.pointer];

        if (pc >= frame->end) {
            if (frame->kind == FRAME_MAIN) {
                break;
            }
            if (frame->kind == FRAME_FUNCTION) {
                vm.pointer = frame->call_p;
            }
            vm.depth--;
            continue;
        }

        switch (program->code[pc]) {
        case '>':
            if (vm.pointer == TAPE_SIZE - 1) {
                FAIL("pointer moved past cell 29999");
            }
            vm.pointer++;
            frame->pc = pc + 1;
            break;
        case '<':
            if (vm.pointer == 0) {
                FAIL("pointer moved before cell 0");
            }
            vm.pointer--;
            frame->pc = pc + 1;
            break;
        case '+':
            (*cell)++;
            frame->pc = pc + 1;
            break;
        case '-':
            (*cell)--;
            frame->pc = pc + 1;
            break;
        case '.':
            putchar(*cell);
            frame->pc = pc + 1;
            break;
        case ',': {
            int ch;

            fflush(stdout);
            ch = getchar();
            *cell = (unsigned char)((ch == EOF) ? 0 : ch);
            frame->pc = pc + 1;
            break;
        }
        case '[':
            frame->pc = (*cell == 0) ? program->jump[pc] + 1 : pc + 1;
            break;
        case ']':
            frame->pc = (*cell != 0) ? program->jump[pc] : pc + 1;
            break;
        case '{': {
            Function *function = &vm.functions[*cell];

            function->program = program;
            function->start = pc + 1;
            function->end = program->jump[pc];
            function->defined = 1;
            frame->pc = program->jump[pc] + 1;
            break;
        }
        case '!': {
            const Function *function = &vm.functions[*cell];
            Frame call;
            char message[40];

            if (!function->defined) {
                sprintf(message, "undefined function %d", (int)*cell);
                FAIL(message);
            }
            if (vm.pointer == TAPE_SIZE - 1) {
                FAIL("pointer moved past cell 29999");
            }
            memset(&call, 0, sizeof(call));
            call.program = function->program;
            call.pc = function->start;
            call.end = function->end;
            call.call_p = vm.pointer;
            call.kind = FRAME_FUNCTION;
            frame->pc = pc + 1;
            if (!frame_push(&vm, &call)) {
                status = memory_failure();
                goto done;
            }
            vm.pointer++;
            break;
        }
        case '?':
            frame->pc = (*cell != 0) ? pc + 1 : program->jump[pc];
            break;
        case ':':
            frame->pc = program->jump[pc];
            break;
        case ';':
            frame->pc = pc + 1;
            break;
        case '*':
            NEED_NEXT_CELL();
            *cell = (unsigned char)(*cell * cell[1]);
            frame->pc = pc + 1;
            break;
        case '/':
            NEED_NEXT_CELL();
            *cell = (cell[1] == 0) ? 0 : (unsigned char)(*cell / cell[1]);
            frame->pc = pc + 1;
            break;
        case '%':
            NEED_NEXT_CELL();
            *cell = (cell[1] == 0) ? 0 : (unsigned char)(*cell % cell[1]);
            frame->pc = pc + 1;
            break;
        case '=':
            NEED_NEXT_CELL();
            *cell = (unsigned char)(*cell == cell[1]);
            frame->pc = pc + 1;
            break;
        case '^':
            if (!stack_push(&vm, *cell)) {
                status = memory_failure();
                goto done;
            }
            frame->pc = pc + 1;
            break;
        case '_':
            *cell = (vm.stack_length > 0) ? vm.stack[--vm.stack_length] : 0;
            frame->pc = pc + 1;
            break;
        case '\'':
            frame->saved = vm.pointer;
            frame->has_saved = 1;
            frame->pc = pc + 1;
            break;
        case '"':
            if (!frame->has_saved) {
                FAIL("no saved position; use ' before \"");
            }
            vm.pointer = frame->saved;
            frame->pc = pc + 1;
            break;
        case '|':
            *cell = 255;
            frame->pc = pc + 1;
            break;
        case '&':
            NEED_NEXT_CELL();
            cell[1] = *cell;
            frame->pc = pc + 1;
            break;
        case '~': {
            unsigned char swap;

            NEED_NEXT_CELL();
            swap = *cell;
            *cell = cell[1];
            cell[1] = swap;
            frame->pc = pc + 1;
            break;
        }
        case '\\': {
            const Program *imported = NULL;
            Frame run;

            status = import_program(&vm, program, pc, &imported);
            if (status != BTWA_EXIT_OK) {
                goto done;
            }
            memset(&run, 0, sizeof(run));
            run.program = imported;
            run.end = imported->length;
            run.kind = FRAME_IMPORT;
            frame->pc = pc + 1;
            if (!frame_push(&vm, &run)) {
                status = memory_failure();
                goto done;
            }
            break;
        }
        default:
            /* '}' is never reached: a function body stops before it. */
            FAIL("unsupported command");
        }
    }

#undef NEED_NEXT_CELL
#undef FAIL

done:
    fflush(stdout);
    machine_release(&vm);
    return status;
}
