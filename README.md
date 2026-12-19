# btwA

btwA is a tiny esoteric programming language with exactly eight commands: `> < + - . , [ ]`. Every other character is ignored. **Warning:** command symbols written inside comments still run, so never write `. , + - < > [ ]` inside a comment. A program works on a tape of 30,000 cells, a data pointer, and an execution position that walks through the code.

btwA is based on the original Brainfuck model, and credit for the idea goes to Urban Müller. It keeps the same eight-command model under a new name, a new file extension (`.btwa`), and its own documentation. The language is **frozen**: nothing beyond these eight commands will be added.

> **Looking for the extended version?** BFX (Brainfuck Extended) lives in [`extended/`](extended/README.md). It is a separate extension with additional symbol-only commands; btwA itself remains frozen. The BFX README is available in Egyptian Arabic and English.

## Why btwA exists

btwA is for learning and experimenting with the smallest useful programming model: no variables, no functions, no literals, no hidden extras. It is also a complete, small project for studying how an interpreter is built.

Be honest about what it is: **The rules take 10 minutes to learn, but writing large programs in it is hard and takes practice.** It is not easier than Python for writing real programs, and it is not meant to replace general-purpose languages.

## Build and run in 3 commands

Requirements: `make` and a working compiler toolchain on Linux and macOS, or the included `build.bat` script on Windows 10/11. No external libraries are needed; toolchain details for each platform are in [docs/05-building-the-interpreter.md](docs/05-building-the-interpreter.md).

On Linux and macOS, from the project root:

```sh
make
make test
./btwa examples/btwa/hello_world.btwa
```

On Windows 10/11, from Command Prompt in the project root:

```bat
build.bat
build.bat test
.\btwa.exe examples\btwa\hello_world.btwa
```

The interpreter is run as `btwa file.btwa` only, with no extra options. Input for `,` comes from standard input. On Windows the executable is `btwa.exe`; use `.\btwa.exe` in place of `./btwa`.

## Size ceilings

Both limits are **maximums, not targets**:

- The `btwa` executable must be at most 500 KB.
- All project files together (excluding the executable, `.git`, and other build output) must be at most 500 KB.

The project is kept small because it is simple, not because it is padded toward a number.

## Documentation (Arabic)

- [01 — مقدمة (Introduction, background, and sources)](docs/01-intro.md)
- [02 — مواصفات اللغة (Language specification and fixed decisions)](docs/02-spec.md)
- [03 — كيف تعمل btwA؟ (Mental model, loops, and a full step-by-step trace)](docs/03-how-it-works.md)
- [04 — أمثلة: Python مقابل btwA (Examples explained)](docs/04-examples.md)
- [05 — بناء المفسّر (Building the interpreter)](docs/05-building-the-interpreter.md)
- [06 — القرارات الثابتة (Decisions left open by the original model)](docs/06-decisions.md)
- [أفكار مقترحة (Ideas — not implemented)](docs/ideas.md)

## Project layout

```text
btwA/
├── README.md
├── LICENSE
├── Makefile
├── build.bat
├── docs/
│   ├── 01-intro.md
│   ├── 02-spec.md
│   ├── 03-how-it-works.md
│   ├── 04-examples.md
│   ├── 05-building-the-interpreter.md
│   ├── 06-decisions.md
│   └── ideas.md
├── src/
│   ├── main.c
│   ├── program.c / program.h
│   ├── vm.c / vm.h
│   └── errors.c / errors.h
├── examples/
│   ├── btwa/
│   └── python/
├── extended/
│   ├── README.md
│   ├── SPEC.md
│   ├── bfx.py
│   ├── examples/
│   └── tests/
└── tests/
    ├── run_tests.sh
    ├── run_tests.ps1
    └── cases/
```

## License

Apache License 2.0 — see [LICENSE](LICENSE).
