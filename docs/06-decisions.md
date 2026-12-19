# Fixed Decisions

The original Brainfuck specification leaves some details open. btwA chose the following decisions, which are part of the definition of the language itself and not details that may vary between implementations. The reasons are summarized briefly to explain why each decision was made.

## 1. Tape: 30,000 cells, all starting at zero

The tape consists of 30,000 cells numbered from 0 to 29,999, and every cell starts at value 0. This number comes from the original Brainfuck implementation. It is large enough for educational and small programs, and small enough to stay clear.

## 2. Cell: from 0 to 255 with wrapping

Every cell holds a value from 0 to 255. When it goes past the upper limit it wraps to zero, and when it goes below zero it wraps to 255:

- `255 + 1` becomes `0`.
- `0 - 1` becomes `255`.

There is no stop and no error at either limit; value wrapping is intentional, normal behavior. This makes program behavior consistent everywhere.

## 3. The pointer starts at cell 0

At the start of any program, the pointer is at the first cell, cell number 0. The programmer does not need to write a command to initialize the pointer.

## 4. End of input means the value 0

When `,` reads and no bytes remain in the input, it stores 0 in the current cell. This is btwA's definition of end of input (EOF), and it is different from any internal value the operating system or interpreter might use. If the input actually contains the byte with value 0, the result is the same: 0 in the cell.

## 5. Moving off the tape is a runtime error

If the pointer tries to move before cell 0 or after cell 29,999, the program stops immediately with a clear runtime error message that includes the command's location, and the exit code is 3.

This is a defined language error, not random memory behavior. If there was earlier output, it may already have appeared before the error.

## 6. Brackets are checked before execution

The brackets `[` and `]` must be balanced. Balance is checked before any command runs:

- A `]` without a preceding `[` is an error.
- A `[` left without a following `]` is an error.

In both cases an error message gives the line and column, the exit code is 2, and no command in the program is executed at all. Line and column numbering starts at 1, and every character other than a line break increases the column by 1, even if the character is ignored.

## 7. `[ ]` is a while loop

The loop checks the current cell before every round:

- At `[`: if the cell is 0, the whole loop body is skipped.
- At `]`: if the cell is not 0, execution returns to `[`.

Therefore the loop may run zero or more times, and loops may be nested. An empty loop `[]` skips itself when the cell is 0, and runs forever when the cell is not 0.

## 8. Other characters are comments, but command symbols inside them execute

Any character that is not one of the symbols `. , + - < > [ ]` is ignored during program execution. This allows notes between commands, but it is not a comment in the usual sense used by other languages.

**Warning:** if you write any of the eight symbols inside a note, it is treated as a command and executed. Therefore do not use `. , + - < > [ ]` inside comments, no matter how innocent they seem, such as a period at the end of a sentence or an arrow in an explanation.

## 9. Exit codes

| Code | Meaning |
|---:|---|
| 0 | Success |
| 1 | Usage error (such as passing no file or more than one file) or a file-read error |
| 2 | Bracket balance error |
| 3 | Runtime error (such as moving off the tape) |

## General rule: the language is frozen

No new commands are added to btwA, and the meanings of the eight commands are not changed. Any idea for extending the language belongs only in [Suggested ideas](ideas.md) and is not implemented.
