# Building the Interpreter

This is the only documentation file that discusses the **C** language and implementation details of the btwA interpreter. The btwA language itself is defined independently of C in the [Specification](02-spec.md).

## Requirements

- A C compiler supporting the **C99** standard (such as `cc`, `gcc`, or `clang`; on Windows, MSVC or MinGW-w64 can be used). The `Makefile` uses `cc` by default, and another compiler can be selected with `make CC=clang`.
- On Linux and macOS: the `make` tool.
- On Windows 10/11: `build.bat` with MSVC (`cl`) or MinGW-w64 (`gcc` or `clang`) is enough; `make` is not required. The test script uses PowerShell, which is already included in Windows 10/11.
- No external libraries are required; only the C standard library is used.

### Setting up tools by platform

| Platform | Suggested tools |
|---|---|
| Debian / Ubuntu | `sudo apt install build-essential` |
| Fedora / RHEL | `sudo dnf install gcc make binutils` |
| Arch Linux | `sudo pacman -S base-devel` |
| Alpine Linux | `sudo apk add build-base` |
| macOS | `xcode-select --install` |
| Windows 10/11 (MSVC) | Install Visual Studio Build Tools with the Desktop development with C++ workload, then open x64 Native Tools Command Prompt for VS |
| Windows 10/11 (MinGW) | Install MSYS2 and MinGW-w64, and add `gcc` and `strip` to `PATH` |

## Build commands

### Linux and macOS

From the project root:

```sh
make          # build the btwa executable
make test     # run all tests
make clean    # remove the executable and object files
```

### Windows 10/11

From Command Prompt at the project root:

```bat
build.bat
build.bat test
build.bat clean
```

`build.bat` looks for `cl`, then `gcc`, then `clang` in that order, builds `btwa.exe`, and stops with a clear message if none of them is found. `build.bat test` builds and then runs the tests, and `build.bat clean` removes `btwa.exe` and object files.

After building:

```bat
.\btwa.exe examples\btwa\hello_world.btwa
```

GNU make can also be used on Windows through MSYS2 or MinGW; in that case the `Makefile` builds `btwa.exe`, and `make test` runs `tests/run_tests.ps1` automatically.

### Compiler options

The options used with `cc`, `gcc`, and `clang` (in the `Makefile` and `build.bat`) are:

```text
-std=c99 -Wall -Wextra -Os
```

Then `strip` is run on the executable where available. For MSVC, the following is used:

```text
/W4 /O1 /MT /D_CRT_SECURE_NO_WARNINGS
```

The `/MT` option links the C runtime library statically into `btwa.exe` so the executable works on Windows 10/11 without installing extra packages. Linking on Linux and macOS is dynamic with the system library (there is no `-static` option), while MinGW links with the standard system libraries on Windows.

The goal is to keep both the executable size and the total project file size below 500 KB, treating that as a **maximum**, not a target to approach.

## Source files and each file's responsibility

| File | Responsibility |
|---|---|
| `src/main.c` | Reads command-line arguments and verifies that exactly one file path is given, then calls the program loader and runner and returns the appropriate exit code. It contains no language logic. On Windows it also sets `stdin`, `stdout`, and `stderr` to binary mode before any output or error message. |
| `src/program.h` and `src/program.c` | Open the file and read it completely with `fread`, keeping only the eight symbols while recording the line and column of each command. Then they check bracket balance using a stack and build a jump table between each matching `[` and `]`. On error they print a message and return the appropriate error code. |
| `src/vm.h` and `src/vm.c` | Run the program: a tape of 30,000 `unsigned char` cells, a pointer, and an execution loop with a `switch` over the eight commands. They also handle input and output. |
| `src/errors.h` and `src/errors.c` | Define the exit codes (`0`, `1`, `2`, and `3`) and functions that print error messages to standard error. |
| `Makefile` | Defines the `all`, `test`, and `clean` targets and build rules for Linux, macOS, and MSYS2/MinGW. |
| `build.bat` | Builds `btwa.exe` on Windows 10/11 using MSVC, MinGW-w64, or Clang, with `test` and `clean` commands. |
| `tests/run_tests.sh` | Runs the test cases and compares outputs and exit codes on Linux, macOS, and MSYS2/Git Bash. |
| `tests/run_tests.ps1` | Runs the same cases on Windows using built-in PowerShell. |

Comments in the C files are written in English, as is this documentation.

## How the interpreter works

1. **Read the file:** the file is opened in binary mode (`"rb"`) and all of its contents are read with `fread`.
2. **Filter commands:** the interpreter walks the file contents character by character. If a character is one of the eight symbols, it is added to the command array along with its line and column numbers. Other characters are ignored. Counting starts at 1, and every character other than a line break increases the column.
3. **Check brackets and build the jump table:** it makes one pass over the commands. At `[`, its position is pushed onto the stack; at `]`, the most recent `[` is popped and the two positions are linked in the jump table. If a `]` appears without a `[`, or a `[` is left without a `]`, a message including the line and column is printed and the program returns exit code `2` without executing any command.
4. **Execute:** the execution loop starts at the first command. Each command changes the current cell, the pointer, or the execution position according to the language rules.
5. **Clean up:** all allocated memory is freed, and the appropriate exit code is returned.

## Sensitive implementation details

- **Cell wrapping:** cells are of type `unsigned char`, so incrementing 255 gives 0 and decrementing 0 gives 255 according to the C standard, with no undefined behavior.
- **End of input:** the value returned by `getchar()` at end of input is `EOF` (value -1 in C), but the interpreter converts it to 0 before storing it in the cell, applying the btwA rule. The user never sees the `EOF` value.
- **Tape boundaries:** before every `>` or `<`, the pointer is checked explicitly. Trying to move before cell 0 or after cell 29,999 produces a runtime error with exit code `3`, and the command is not left to memory behavior.
- **Loop jumps:** at `[` with cell value 0, the execution position moves to just after the matching `]`. At `]` with a nonzero cell value, it returns to the matching `[`. The jump table makes these jumps direct.
- **Input and output:** `.` writes a byte through `putchar`, and `,` reads a byte through `getchar`. `fflush(stdout)` is called before every read and at the end of execution (including the pointer-error path) so earlier output appears.
- **Windows:** at the start of `main`, `_setmode` is called on `stdin`, `stdout`, and `stderr` to switch them to `_O_BINARY` before any error message or execution. This prevents newline translation to CRLF, so written and read bytes and error messages (including usage, file, and bracket errors) match Linux and macOS even when output is redirected.
- **Exit codes:** `0` success, `1` usage or file-read error (or out of memory), `2` bracket error, `3` runtime error.

## Tests

- On Linux, macOS, and MSYS2/Git Bash: `make test` or `./tests/run_tests.sh`; this uses `tests/run_tests.sh`.
- On Windows: `build.bat test`; this uses `tests/run_tests.ps1` through PowerShell.

Both scripts find every `.btwa` file in `tests/cases/`, run the interpreter on it, and then:

- Compare standard output (stdout) with the `<name>.expected` file using an exact binary comparison.
- Compare the exit code with the expected exit code, which is `0` by default or the value in `<name>.exit` if present.
- If an input file `<name>.in` exists, pass it as standard input.
- If a `<name>.stderr` file exists, compare the standard error message with it.

They also check usage and file-read error cases (exit code `1`). The tests verify language behavior: outputs and exit codes, not internal code details.

## Extended BFX interpreter

The extended language, BFX, has its own Python interpreter and documentation. See [extended/README.md](../extended/README.md) for usage and [extended/SPEC.md](../extended/SPEC.md) for the full specification.
