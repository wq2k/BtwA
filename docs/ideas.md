# Suggested Ideas (Not Implemented)

btwA is a **frozen** language. Everything on this page is only a suggestion for thought or for independent projects; none of it is implemented, and none of it will be added to the language. The presence of these ideas here does not change the specification or the eight commands.

- **Real comments:** for example, a special marker that starts a comment running to the end of the line, so command symbols written inside notes are not executed. This would need a new rule, so it was not added.
- **Alternative end-of-input policy:** allow choosing the value that `,` stores at end of input instead of the fixed 0. This would change the meaning of existing programs, so 0 remains the only rule.
- **Adjustable tape:** an option to change the number of cells or make moving off either end wrap to the other end. Currently the size is fixed at 30,000 and leaving the tape is a runtime error.
- **Educational trace mode:** show the tape, pointer, and execution position after every step to help beginners. It could be a separate tool, but it is not a command in the language.
- **Step limit:** stop non-terminating programs after a certain number of steps. Theoretically useful, but it changes the behavior of non-terminating programs, so it was not added.
- **Helper names or constants:** for example, giving names to cell positions or writing ready-made values. Anything like this adds new concepts to the frozen language, so it belongs in another language or a separate project.
- **Richer error messages:** suggest the error location in the original source code with a short excerpt. Runtime tools can be improved without changing the language itself.
