# Examples: Python vs btwA

Each example exists in two files: a btwA version in `examples/btwa/` and a Python version in `examples/python/`. The `.btwa` files contain code only, with no comments, because any command symbol inside a comment would execute. All the explanation is here.

> Reminder: `.` prints the value as-is and does not add a newline. Therefore some btwA outputs do not end with a newline, while Python's `print` adds one. We point this out in each example.

## 1. Hello World

**Python:** [hello_world.py](../examples/python/hello_world.py)

```python
print("Hello World!")
```

**btwA:** [hello_world.btwa](../examples/btwa/hello_world.btwa)

```text
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
```

**Output in both versions:**

```text
Hello World!
```

This program builds the required character values in the tape cells (including the space and the exclamation mark), then prints them one after another, and finishes by printing the newline value. It repeatedly uses nested loops to build large numbers such as 72 and 101 without writing dozens of plus signs directly.

## 2. Print one character

**Python:** [print_one_character.py](../examples/python/print_one_character.py)

```python
print("A")
```

**btwA:** [print_one_character.btwa](../examples/btwa/print_one_character.btwa)

```text
++++++++[>++++++++<-]>+.
```

**Output:**

- btwA prints `A` only, with no newline.
- Python prints `A` followed by a newline.

How does the btwA program work? We put 8 in cell 0, then the loop adds 8 to cell 1 on every round, so cell 1 reaches 64. Then we move to cell 1 and add 1, making the value 65, which is the character code for `A`. Finally, `.` prints it.

## 3. Add 2 + 3

**Python:** [add_two_and_three.py](../examples/python/add_two_and_three.py)

```python
a = 2
b = 3
print(a + b)
```

**btwA:** [add_two_and_three.btwa](../examples/btwa/add_two_and_three.btwa)

```text
++>+++<[->+<]>>++++++[<++++++++>-]<.
```

**Output:**

- btwA prints `5` only, with no newline.
- Python prints `5` followed by a newline.

In btwA there are no variables and no built-in addition operation, so we store the two numbers in two cells:

1. `++` puts 2 in cell 0.
2. `>+++` moves to cell 1 and puts 3 there.
3. `<` moves the pointer back to cell 0.
4. `[->+<]` is a loop that decrements cell 0 and increments cell 1 on every round, until cell 0 is empty. This moves the value 2 into cell 1, making it 5.
5. `>>++++++[<++++++++>-]<` builds the value 48 in cell 2 and adds it to cell 1, making it 53. The value 53 is the character code for `5`.
6. `.` prints cell 1, so `5` appears.

The full step-by-step explanation with a value table is in [How btwA works](03-how-it-works.md).

## 4. Counter from 0 to 4

**Python:** [counter.py](../examples/python/counter.py)

```python
for i in range(5):
    print(i, end="")
```

**btwA:** [counter.btwa](../examples/btwa/counter.btwa)

```text
++++++[>++++++++<-]>>+++++[<.+>-]
```

**Output in both versions (with no newline):**

```text
01234
```

The idea:

- `++++++[>++++++++<-]` puts 48 in cell 1, because 6 × 8 = 48, and 48 is the character code for `0`.
- `>>+++++` puts 5 in cell 2, which is the number of rounds needed.
- On every round, the loop `[<.+>-]` moves to cell 1 and prints its value, then increments it by 1, then returns to cell 2 and decrements it by 1. It repeats five times, printing `0`, then `1`, then `2`, then `3`, then `4`.

## 5. Echo input

**Python:** [echo.py](../examples/python/echo.py)

```python
import sys
sys.stdout.write(sys.stdin.read())
```

**btwA:** [echo.btwa](../examples/btwa/echo.btwa)

```text
,[.,]
```

If the input is, for example:

```text
Hello, btwA!
line 2
```

then the output in both versions is the same text:

```text
Hello, btwA!
line 2
```

How does `,[.,]` work?

1. `,` reads the first character and puts it in cell 0.
2. `[` checks cell 0. If it is 0 (meaning the input is empty or has ended), the loop is skipped and the program ends.
3. Inside the loop: `.` prints the current character, then `,` reads the next character, then `]` returns execution to `[` if the new value is not 0.

When the input ends, `,` stores 0, so the loop ends. Therefore the program works with input of any length. One subtle point: if the input contains the byte with value 0, echo stops there because the loop treats it as the end; the Python version, however, reads the whole text. This difference does not show up with normal text input.

## Running the examples

From the project root:

```sh
./btwa examples/btwa/hello_world.btwa
./btwa examples/btwa/add_two_and_three.btwa
echo "Hello, btwA!" | ./btwa examples/btwa/echo.btwa
```

On Windows the executable is `btwa.exe`, and the corresponding commands are written in a form that suits your environment.
