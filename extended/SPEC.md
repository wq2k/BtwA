# BFX — Extended Brainfuck Language Specification

BFX is classic Brainfuck with eight additional families of symbol-only
commands. The original eight commands keep their exact names and behavior.
The new syntax uses symbols only; letters and digits are never commands.

## 1. Modes

- **Classic mode (default):** only `> < + - . , [ ]` are commands. Every other
  byte, including all new symbols below, is a comment.
- **Extended mode:** enabled when the program file name ends in `.bfx`
  (case-insensitive) or when `--extended` is passed. All commands in this
  document are active.

Mode selection does not change the behavior of the original eight commands.
All block symbols in the source are parsed before execution starts, including
blocks inside function bodies and unselected conditional branches.

## 2. Execution model

- **Tape:** an array of cells indexed `0, 1, 2, ...`, unbounded to the right.
  All cells start at `0`. Cells beyond the highest index used so far are
  logically zero. The tape has a left boundary at index `0`; executing `<` at
  index `0` is a runtime error (exit code `3`).
- **Pointer `p`:** starts at `0`. It always satisfies `p >= 0`.
- **Cell size:** `8` bits by default (values `0..255`). `--cell-size 32`
  selects 32-bit cells (values `0..4294967295`). All cell arithmetic wraps
  modulo `2^8` or `2^32`: in 8-bit mode `255 + 1 = 0` and `0 - 1 = 255`.
- **Execution position:** walks through the filtered command stream from left
  to right unless a jump, loop, branch, call, or return changes it.
- **Data stack:** one stack of cell values, initially empty, shared by the
  whole program (including functions and imported files).
- **Function table:** maps a function ID (the full cell value at definition
  time) to a function body. It is shared by the whole program.
- **Saved pointer slot:** each invocation context (main program, function
  call, imported file) has one slot used by `'` and `"`. It starts **unset** in
  every new context. `"` while the current slot is unset is a runtime error
  (exit code `3`). On a function call or import, the caller's slot is saved and
  restored on return; the callee/imported file starts with an unset slot.

## 3. Classic commands (both modes)

| Command | Meaning |
|---|---|
| `>` | Move the pointer one cell to the right. |
| `<` | Move the pointer one cell to the left. At cell `0`: runtime error, exit `3`. |
| `+` | Add `1` to the current cell, wrapping at the cell maximum. |
| `-` | Subtract `1` from the current cell, wrapping at `0`. |
| `.` | Write the current cell as one byte (the low 8 bits in 32-bit mode). |
| `,` | Read one byte from input and store it in the current cell. At end of input, store `0`. In 32-bit mode the byte is zero-extended. |
| `[` | If the current cell is `0`, jump to just after the matching `]`. |
| `]` | If the current cell is not `0`, jump back to the matching `[`. |

`[ ... ]` is a while loop and may be nested. Command symbols written inside
comments are still active; every byte that is not a command is ignored.

## 4. Extended commands (extended mode only)

| Symbol | Meaning |
|---|---|
| `{ ... }` | Define a function whose ID is the current cell value. The body is skipped while defining, the pointer does not move, and the definition takes effect immediately. A later definition with the same ID replaces the earlier one. |
| `!` | Call the function whose ID is the current cell value. Execution starts at pointer `p + 1`. When the body ends, the pointer returns to the caller's `p` (the call-site pointer) and execution continues after `!`. Calling an undefined ID is a runtime error (exit `3`). |
| `? A : B ;` | If the current cell is not `0`, run `A`; otherwise run `B`. The `: B` part is optional: `? A ;` runs `A` when nonzero and does nothing when zero. Empty branches are allowed. |
| `*` | `cell[p] = cell[p] * cell[p+1]`, wrapped to the cell size. |
| `/` | `cell[p] = cell[p] / cell[p+1]` (unsigned integer division). If `cell[p+1]` is `0`, the result is `0`. |
| `%` | `cell[p] = cell[p] % cell[p+1]` (unsigned remainder). If `cell[p+1]` is `0`, the result is `0`. |
| `=` | `cell[p] = 1` if `cell[p] == cell[p+1]`, otherwise `0`. |
| `^` | Push the current cell value onto the data stack. |
| `_` | Pop the data stack into the current cell; `0` if the stack is empty. |
| `'` | Save the current pointer position in the current context's saved pointer slot. |
| `"` | Move the pointer to the saved position. Runtime error (exit `3`) if the current slot is unset. |
| `\|` | Write the end marker into the current cell: `255` in 8-bit mode, `4294967295` in 32-bit mode. |
| `&` | Copy: `cell[p+1] = cell[p]`. The pointer and `cell[p]` are unchanged. |
| `~` | Swap `cell[p]` and `cell[p+1]`. The pointer is unchanged. |
| `\` | Import and run a file (see section 8). |

For commands using `cell[p+1]`, if that cell has never been touched it is `0`.

## 5. Blocks, nesting, and syntax errors

`[ ]`, `{ }`, and `? : ;` are blocks and must be properly nested. A unified
stack matches openers and closers before execution:

- `]` closes the nearest open `[`.
- `}` closes the nearest open `{`.
- `;` closes the nearest open `?`.
- `:` belongs to the nearest open `?`; a `?` may contain at most one `:`.
  A `:` or `;` is valid only when the nearest open block is that `?`.

Crossing blocks such as `[ }` or `{ ]`, an unmatched closer, an extra `:`, a
missing closer, or a missing `;` are syntax/bracket errors: exit code `2`,
clear message with file, line, and column, and (for the main file) nothing is
executed. Unknown bytes remain comments in extended mode.

## 6. Functions and calls

- When `{` is executed, the current cell value is the function ID and the pair
  `(body_start, matching_close_brace)` is stored in the function table. The
  interpreter skips directly past the matching `}`. Definitions may appear
  anywhere, including inside branches, loops, functions, and imported files;
  only an executed `{` creates a definition.
- `!` reads the ID from the current cell. If the ID is undefined, runtime error
  `3`. Otherwise the body runs with the pointer set to `p + 1`, sharing the
  same tape, data stack, and function table.
- A call saves the caller's pointer `p` and saved pointer slot, gives the
  callee an unset saved pointer slot, and pushes a call frame. When the body
  reaches its closing `}` (or an empty body immediately), the frame returns:
  the pointer becomes the caller's `p`, the caller's saved slot is restored,
  and execution resumes after `!`.
- Calls may be recursive; each call has its own call frame and saved slot.
  The data stack is global and is not saved or cleared by calls.

## 7. Conditionals

- At `?`, if the current cell is nonzero, execution enters `A`; if it is zero,
  execution jumps to just after `:` (or just after `;` when there is no `:`).
- In the true branch, reaching `:` jumps to just after the matching `;`.
- In the false branch, reaching `;` simply continues after `;`.
- Conditionals do not save the pointer or saved slot, and their branches may
  contain any other commands or blocks.

## 8. Imports

When `\` executes:

1. The interpreter reads cells starting at `p`, `p+1`, ... until the first
   cell whose **full value** is `0`. Each preceding cell contributes its low
   8 bits as one byte of the file name. The pointer does not move while
   reading the name. An empty name is a runtime error (exit `3`).
2. Relative names are resolved against the directory containing the file that
   contains the `\` (not the process working directory). Absolute names are
   used as written.
3. The imported file is read and parsed in extended mode with the same cell
   size. If it cannot be read, exit `1`; if it has a block/syntax error, exit
   `2` with its own file, line, and column.
4. The imported program runs on the same tape, starting at the current pointer
   `p`, sharing the data stack, function table, and the current pointer. The
   caller's saved slot is saved and restored; the imported context starts with
   an unset saved slot. When the imported file ends, execution resumes after
   `\` with the pointer wherever the imported file left it (imports do not
   move the pointer back automatically).

Imports may nestedly import other files, recursively, and may define or call
functions. Output already produced before a runtime/import error is kept.

## 9. 32-bit mode details

- `--cell-size 8` is the default; `--cell-size 32` selects 32-bit cells.
  Any other value is a usage error (exit `1`).
- `+`, `-`, `*`, `/`, `%`, `=`, `&`, `~`, `^`, `_`, and `|` use the full cell
  width. Division and remainder are unsigned floor division / remainder.
- `.` writes `cell[p] & 0xFF` as one raw byte.
- `,` stores the input byte `0..255` (or `0` at EOF) zero-extended.
- Function IDs are full cell values.
- Import file names use the low 8 bits of each cell until a full cell is `0`.

## 10. Command-line interface and exit codes

```
python3 bfx.py [--extended] [--cell-size 8|32] FILE
```

Options may appear before or after `FILE`; `--` ends option parsing.
Exactly one file is required.

| Exit code | Meaning |
|---|---|
| `0` | Success. |
| `1` | Usage error or file-read error (main file or an imported file). |
| `2` | Block/bracket syntax error. |
| `3` | Runtime error: pointer left of cell `0`, undefined function call, `"` with unset saved slot, or empty import name. |

On success and before reading input or reporting an error, buffered standard
output is flushed. Binary data is written unchanged on standard output.

## 11. Examples

All examples except the compatibility example run in extended mode (`.bfx` or
`--extended`):

1. `+{.+}>>++++++++[<++++++++>-]<+<!!` → `AB`
2. `++++++>+++++++++++<*.` → `B`
3. `++++++>+++++++++++<*^[-]_.` → `B`
4. `,?>++++++++[>++++++++<-]>+.:>+++++++++[>+++++++<-]>+.;` → `A` for nonzero
   input, `@` for zero input or EOF
5. `++++++++[>++++++++<-]>+&>.` → `A`
6. `++++++++[>++++++++<-]>+>++<~>.` → `A`
7. `++++++++[>++++++++<-]>+. ! ? done ; *` in classic mode → `A`
8. Hello World in either mode:
   `++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.`
   → `Hello World!` followed by a newline
