# How Does btwA Work?

## Mental model: just three things

When running a btwA program, imagine three things:

1. **Tape:** a long row of 30,000 cells. Every cell holds a value from 0 to 255, and all cells start at value 0.
2. **Data Pointer:** a number that selects the current cell we are working on. It is not a machine memory address, just a position on the tape. The pointer starts at cell 0.
3. **Execution Position:** our current place inside the code. It starts at the first command and advances one command at a time.

Before any command begins executing, only the eight commands are collected from the file and all other characters are ignored. Then the brackets are checked and jump positions between them are computed. After that, actual execution begins.

## Complete example: adding 2 + 3

The program:

```text
++>+++<[->+<]>>++++++[<++++++++>-]<.
```

The idea:

- Put the value 2 in cell 0.
- Put the value 3 in cell 1.
- The first loop `[->+<]` moves the value of cell 0 into cell 1, so cell 1 becomes 5.
- The second loop `[<++++++++>-]` adds 48 to cell 1, making its value 53. The value 53 is the character code for `5` in ASCII.
- `.` prints cell 1, so the result `5` appears.

Cell 2 was used as a helper counter, and cell 0 returned to zero. Cells 3 through 29,999 stay 0 throughout the example.

The following table records the state **after each command executes**, moment by moment. The "Pointer" column is the current cell number, and "Output" is what has been printed up to that moment.

| Step | Command | Pointer | Cell 0 | Cell 1 | Cell 2 | Output |
|---:|:---:|---:|---:|---:|---:|:---:|
| 0 | — (before execution) | 0 | 0 | 0 | 0 | — |
| 1 | `+` | 0 | 1 | 0 | 0 | — |
| 2 | `+` | 0 | 2 | 0 | 0 | — |
| 3 | `>` | 1 | 2 | 0 | 0 | — |
| 4 | `+` | 1 | 2 | 1 | 0 | — |
| 5 | `+` | 1 | 2 | 2 | 0 | — |
| 6 | `+` | 1 | 2 | 3 | 0 | — |
| 7 | `<` | 0 | 2 | 3 | 0 | — |
| 8 | `[` | 0 | 2 | 3 | 0 | — |
| 9 | `-` | 0 | 1 | 3 | 0 | — |
| 10 | `>` | 1 | 1 | 3 | 0 | — |
| 11 | `+` | 1 | 1 | 4 | 0 | — |
| 12 | `<` | 0 | 1 | 4 | 0 | — |
| 13 | `]` | 0 | 1 | 4 | 0 | — |
| 14 | `[` | 0 | 1 | 4 | 0 | — |
| 15 | `-` | 0 | 0 | 4 | 0 | — |
| 16 | `>` | 1 | 0 | 4 | 0 | — |
| 17 | `+` | 1 | 0 | 5 | 0 | — |
| 18 | `<` | 0 | 0 | 5 | 0 | — |
| 19 | `]` | 0 | 0 | 5 | 0 | — |
| 20 | `>` | 1 | 0 | 5 | 0 | — |
| 21 | `>` | 2 | 0 | 5 | 0 | — |
| 22 | `+` | 2 | 0 | 5 | 1 | — |
| 23 | `+` | 2 | 0 | 5 | 2 | — |
| 24 | `+` | 2 | 0 | 5 | 3 | — |
| 25 | `+` | 2 | 0 | 5 | 4 | — |
| 26 | `+` | 2 | 0 | 5 | 5 | — |
| 27 | `+` | 2 | 0 | 5 | 6 | — |
| 28 | `[` | 2 | 0 | 5 | 6 | — |
| 29 | `<` | 1 | 0 | 5 | 6 | — |
| 30 | `+` | 1 | 0 | 6 | 6 | — |
| 31 | `+` | 1 | 0 | 7 | 6 | — |
| 32 | `+` | 1 | 0 | 8 | 6 | — |
| 33 | `+` | 1 | 0 | 9 | 6 | — |
| 34 | `+` | 1 | 0 | 10 | 6 | — |
| 35 | `+` | 1 | 0 | 11 | 6 | — |
| 36 | `+` | 1 | 0 | 12 | 6 | — |
| 37 | `+` | 1 | 0 | 13 | 6 | — |
| 38 | `>` | 2 | 0 | 13 | 6 | — |
| 39 | `-` | 2 | 0 | 13 | 5 | — |
| 40 | `]` | 2 | 0 | 13 | 5 | — |
| 41 | `[` | 2 | 0 | 13 | 5 | — |
| 42 | `<` | 1 | 0 | 13 | 5 | — |
| 43 | `+` | 1 | 0 | 14 | 5 | — |
| 44 | `+` | 1 | 0 | 15 | 5 | — |
| 45 | `+` | 1 | 0 | 16 | 5 | — |
| 46 | `+` | 1 | 0 | 17 | 5 | — |
| 47 | `+` | 1 | 0 | 18 | 5 | — |
| 48 | `+` | 1 | 0 | 19 | 5 | — |
| 49 | `+` | 1 | 0 | 20 | 5 | — |
| 50 | `+` | 1 | 0 | 21 | 5 | — |
| 51 | `>` | 2 | 0 | 21 | 5 | — |
| 52 | `-` | 2 | 0 | 21 | 4 | — |
| 53 | `]` | 2 | 0 | 21 | 4 | — |
| 54 | `[` | 2 | 0 | 21 | 4 | — |
| 55 | `<` | 1 | 0 | 21 | 4 | — |
| 56 | `+` | 1 | 0 | 22 | 4 | — |
| 57 | `+` | 1 | 0 | 23 | 4 | — |
| 58 | `+` | 1 | 0 | 24 | 4 | — |
| 59 | `+` | 1 | 0 | 25 | 4 | — |
| 60 | `+` | 1 | 0 | 26 | 4 | — |
| 61 | `+` | 1 | 0 | 27 | 4 | — |
| 62 | `+` | 1 | 0 | 28 | 4 | — |
| 63 | `+` | 1 | 0 | 29 | 4 | — |
| 64 | `>` | 2 | 0 | 29 | 4 | — |
| 65 | `-` | 2 | 0 | 29 | 3 | — |
| 66 | `]` | 2 | 0 | 29 | 3 | — |
| 67 | `[` | 2 | 0 | 29 | 3 | — |
| 68 | `<` | 1 | 0 | 29 | 3 | — |
| 69 | `+` | 1 | 0 | 30 | 3 | — |
| 70 | `+` | 1 | 0 | 31 | 3 | — |
| 71 | `+` | 1 | 0 | 32 | 3 | — |
| 72 | `+` | 1 | 0 | 33 | 3 | — |
| 73 | `+` | 1 | 0 | 34 | 3 | — |
| 74 | `+` | 1 | 0 | 35 | 3 | — |
| 75 | `+` | 1 | 0 | 36 | 3 | — |
| 76 | `+` | 1 | 0 | 37 | 3 | — |
| 77 | `>` | 2 | 0 | 37 | 3 | — |
| 78 | `-` | 2 | 0 | 37 | 2 | — |
| 79 | `]` | 2 | 0 | 37 | 2 | — |
| 80 | `[` | 2 | 0 | 37 | 2 | — |
| 81 | `<` | 1 | 0 | 37 | 2 | — |
| 82 | `+` | 1 | 0 | 38 | 2 | — |
| 83 | `+` | 1 | 0 | 39 | 2 | — |
| 84 | `+` | 1 | 0 | 40 | 2 | — |
| 85 | `+` | 1 | 0 | 41 | 2 | — |
| 86 | `+` | 1 | 0 | 42 | 2 | — |
| 87 | `+` | 1 | 0 | 43 | 2 | — |
| 88 | `+` | 1 | 0 | 44 | 2 | — |
| 89 | `+` | 1 | 0 | 45 | 2 | — |
| 90 | `>` | 2 | 0 | 45 | 2 | — |
| 91 | `-` | 2 | 0 | 45 | 1 | — |
| 92 | `]` | 2 | 0 | 45 | 1 | — |
| 93 | `[` | 2 | 0 | 45 | 1 | — |
| 94 | `<` | 1 | 0 | 45 | 1 | — |
| 95 | `+` | 1 | 0 | 46 | 1 | — |
| 96 | `+` | 1 | 0 | 47 | 1 | — |
| 97 | `+` | 1 | 0 | 48 | 1 | — |
| 98 | `+` | 1 | 0 | 49 | 1 | — |
| 99 | `+` | 1 | 0 | 50 | 1 | — |
| 100 | `+` | 1 | 0 | 51 | 1 | — |
| 101 | `+` | 1 | 0 | 52 | 1 | — |
| 102 | `+` | 1 | 0 | 53 | 1 | — |
| 103 | `>` | 2 | 0 | 53 | 1 | — |
| 104 | `-` | 2 | 0 | 53 | 0 | — |
| 105 | `]` | 2 | 0 | 53 | 0 | — |
| 106 | `<` | 1 | 0 | 53 | 0 | — |
| 107 | `.` | 1 | 0 | 53 | 0 | 5 |

After step 107, the program has printed `5` and finished. Notice how the cells move:

- Steps 1–7 set up cell 0 with value 2 and cell 1 with value 3.
- Steps 8–19 are the first loop: each round decrements cell 0 and increments cell 1, until cell 0 becomes zero. This moves the value 2 into cell 1, making it 5.
- Steps 20–28 move the pointer to cell 2 and put the value 6 there.
- Steps 29–105 are the second loop: each round adds 8 to cell 1 and decrements cell 2. It repeats 6 times, adding 48, and cell 1 becomes 53.
- Steps 106–107 move the pointer to cell 1 and print its value, so `5` appears.

## How do loops jump?

The brackets `[` and `]` work together as a loop:

- At `[`: if the current cell is 0, the execution position moves directly to the first command **after** the matching `]`. If it is not 0, execution moves to the first command inside the loop.
- At `]`: if the current cell is not 0, the execution position returns to the matching `[`. If it is 0, execution continues to the command after `]`.

In the previous table, step 13 (the `]` command) is followed directly by step 14 (the `[` command); this is because cell 0 was still 1, so execution returned to the start of the loop. After step 19 (also a `]` command), step 20 is `>`, because cell 0 had become 0, so execution left the loop.

Loops may be nested: each `[` has its own matching `]`, and a pair may contain other complete pairs.

## When are bracket positions computed?

Before any command executes, the interpreter walks the command list once and computes, for each `[`, the position of its matching `]`, and for each `]`, the position of its matching `[`. These positions are stored in a jump table.

During execution the interpreter does not search for the matching bracket every time; it jumps directly to the position computed in advance. If the brackets are not balanced, the interpreter detects that at this early stage, prints the error message with the line and column, and does not execute any command in the program.
