# btwA Language Specification

## Overview

btwA is a scripting programming language with the file extension `.btwa`. It consists of **only eight symbols**, and every other character is treated as a comment and ignored during execution. The language has no variables, functions, numbers or text literals in code, no data types, and no extra commands.

btwA runs on a **tape** of cells, a **pointer** that selects the current cell, and an **execution position** that walks through the commands symbol by symbol. The word "pointer" here means the current cell's position on the tape, not a machine memory address.

## Important warning about comments

Any character that is not one of the eight symbols is ignored. However, **command symbols inside comments still execute**, because the language has no concept of a "comment"; it simply ignores other characters.

> **Do not use the symbols `. , + - < > [ ]` inside your comments.**

## The eight symbols

| Symbol | Meaning | Example |
|:---:|---|---|
| `>` | Move the pointer one cell to the right | `+++>++` — cell 0 becomes 3, then the pointer moves to cell 1 and its value becomes 2. |
| `<` | Move the pointer one cell to the left | `+++>++<` — as above, then the pointer returns to cell 0; cells 0 and 1 have values 3 and 2. |
| `+` | Add 1 to the current cell | `++++++++[>++++++++<-]>+.` — prints `A`. |
| `-` | Subtract 1 from the current cell | `++++++++[>++++++++<-]>+.-.` — prints `A@`. |
| `.` | Print the current cell as a character (one byte as-is) | `++++++++[>++++++++<-]>.` — prints `@`, because its value is 64. |
| `,` | Read one character from input and store it in the current cell | `,.` — if the input is `A`, prints `A`. At end of input it stores 0. |
| `[` | If the current cell is 0, jump execution to just after the matching `]` | `++++++[>++++++++<-]>.` — cell 0 is 6, so execution enters the loop; the final output is `0`. |
| `]` | If the current cell is not 0, return execution to the matching `[` | `++++++[>++++++++<-]>.` — execution returns to `[` while cell 0 is nonzero, then exits after the rounds finish and prints `0`. |

The output in the examples does not add a newline by itself; `.` prints only the value in the cell.

## Loops

Together, `[` and `]` form a loop similar to `while`:

1. When `[` is reached, the current cell is checked. If it is 0, everything between the brackets is skipped and execution continues after `]`.
2. If it is not 0, execution continues after `[`.
3. When `]` is reached, the current cell is checked again. If it is not 0, execution returns to `[` and the round repeats. If it is 0, execution continues after `]`.

Loops may be nested. An empty loop `[]` is skipped when the current cell is 0; when it is not 0, it runs forever because its value never changes.

## Fixed decisions

These decisions are part of the definition of the language, not details that may vary between implementations:

1. **Tape:** 30,000 cells, all starting at 0. Cells are numbered from 0 to 29,999.
2. **Cell value:** an integer from 0 to 255 with wrapping: `255 + 1` becomes 0, and `0 - 1` becomes 255. Reaching either end does not cause an error.
3. **Starting pointer:** the pointer starts at cell 0.
4. **End of input (EOF):** when `,` reaches end of input, it stores the value 0 in the current cell.
5. **Moving off the tape:** if the pointer tries to move before cell 0 or after cell 29,999, a clear runtime error is printed and the program stops.
6. **Bracket balance:** brackets must be balanced, and this is checked **before execution starts**. If they are not balanced, an error message with the line and column is printed and no command is executed. Numbering starts at 1, and every character other than a line break increases the column by 1.
7. **Loop meaning:** `[ ]` is a loop that works like `while`: the cell is checked before every round, and loops may be nested.
8. **Comments:** any character other than the eight symbols is ignored, but command symbols inside comments still execute. Do not write `. , + - < > [ ]` inside comments.
9. **Exit codes:** 0 success, 1 usage or file-read error, 2 bracket error, 3 runtime error.

## What the language does not contain

The language is frozen at these eight symbols. There are no ready-made text-printing commands, no ready-made text input, no compound arithmetic operations, and no way to define variables or functions. Everything you can write is a sequence of the eight symbols, and any other characters are just comments that are ignored (subject to the warning above).

The `.` command writes a byte as-is, and `,` reads a byte as-is. There are no escape characters, no automatic string terminators, and no arithmetic expressions inside the language.
