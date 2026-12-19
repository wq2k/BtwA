# BtwA

**بالعامية المصرية تحت ↓ · English below ↓**

BtwA is a small programming-language project with two parts: the original,
frozen **btwA** language (eight commands) and **BFX (Brainfuck Extended)**, a
separate symbol-only extension. Complete documentation for BFX is in
[`extended/README.md`](extended/README.md) in Egyptian Arabic and English.

---

## بالعامية المصرية

### إيه هو BtwA؟

**BtwA** هو مشروع فيه نسختين من عائلة **Brainfuck**:

1. **btwA** اللغة الأصلية المجمّدة، وفيها **ثمانية أوامر بس**:
   `>` `<` `+` `-` `.` `,` `[` `]` وامتداد ملفاتها `.btwa`.
   المفسّر بتاعها مكتوب بلغة C واسمه `btwa`.
2. **BFX (Brainfuck Extended)** نسخة موسّعة ومنفصلة، فيها نفس الأوامر الثمانية
   وزيادة عليها أوامر كلها رموز للدوال والشروط والحساب والمكدّس والاستيراد.
   امتداد ملفاتها `.bfx` (أو أي ملف مع الخيار `--extended`)، ومفسّرها مكتوب
   بـ Python واسمه `extended/bfx.py`.

اللغة بتشتغل على **شريط** (tape) من الخلايا، و**مؤشر** (pointer) اسمه `p`
بيحدد الخلية الحالية، و**موضع تنفيذ** بيمشي على الأوامر رمز ورا رمز.

- في **btwA** الأصلية: الشريط فيه **30,000 خلية**، كل خلية 8 بت (من 0 لـ 255)
  والعمليات بتلف، والمؤشر بيبدأ عند الخلية 0. الخروج من الشريط من أي ناحية
  خطأ تشغيل.
- في **BFX**: الخلايا 8 بت افتراضيًا أو 32 بت مع `--cell-size 32`، والشريط
  **مفتوح لليمين** (مفيش حد أقصى)، والخلية 0 هي الحد الشمال.

> **خد بالك:** أي رمز أمر مكتوب جوه تعليق بيتنفّذ برضه! يعني لو كتبت `+` جوه
> كومنت، اللغة هتعتبره أمر زيادة. عشان كده بلاش تحط رموز أوامر جوه التعليقات.

### Hello World

البرنامج ده شغّال في **btwA** وفي **BFX** (الوضعين الكلاسيكي والموسّع):

```bfx
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
```

الناتج:

```text
Hello World!
```

### الأوامر الثمانية الأصلية

| الرمز | بيعمل إيه |
|---|---|
| `>` | بيحرّك المؤشر خلية واحدة لليمين. |
| `<` | بيحرّك المؤشر خلية واحدة للشمال. |
| `+` | بيزوّد قيمة الخلية الحالية بواحد، مع اللف عند الحد الأقصى. |
| `-` | بينقّص قيمة الخلية الحالية بواحد، مع اللف عند الصفر. |
| `.` | بيطبع الخلية الحالية كبايت واحد. |
| `,` | بيقرا بايت واحد من الدخل ويخزّنه في الخلية الحالية؛ عند نهاية الدخل يخزّن 0. |
| `[` | بداية حلقة: لو الخلية الحالية 0، بينط للي بعد `]` المطابق. |
| `]` | نهاية حلقة: لو الخلية الحالية مش 0، بيرجع لأول `[` المطابق. |

أوامر **BFX** الإضافية وشرح كل رمز فيها موجودين بالتفصيل في
[`extended/README.md`](extended/README.md).

**فرق مهم:** الوضع الكلاسيكي في BFX بيشغّل الأوامر الثمانية بنفس فكرتها، لكن
شريط BFX مفتوح لليمين بينما btwA الأصلية عندها حد 30,000 خلية.

### تشغيل الأداة

**btwA الأصلية (C):** محتاج `make` ومترجم C على Linux/macOS، أو `build.bat`
على Windows 10/11. من جذر المشروع:

```sh
make
make test
./btwa examples/btwa/hello_world.btwa
```

على Windows:

```bat
build.bat
build.bat test
.\btwa.exe examples\btwa\hello_world.btwa
```

**BFX (Python):** محتاج Python 3. من جذر المشروع:

```sh
python3 extended/bfx.py extended/examples/08_hello_world.bfx
python3 extended/bfx.py --cell-size 32 program.bfx
python3 extended/tests/run_tests.py
```

### التوثيق

- [01 — Introduction](docs/01-intro.md)
- [02 — btwA Language Specification](docs/02-spec.md)
- [03 — How Does btwA Work?](docs/03-how-it-works.md)
- [04 — Examples: Python vs btwA](docs/04-examples.md)
- [05 — Building the Interpreter](docs/05-building-the-interpreter.md)
- [06 — Fixed Decisions](docs/06-decisions.md)
- [Suggested Ideas (not implemented)](docs/ideas.md)
- [BFX README — Egyptian Arabic and English](extended/README.md)
- [BFX Specification](extended/SPEC.md)

### هيكل المشروع

```text
BtwA/
├── README.md
├── LICENSE
├── Makefile
├── build.bat
├── src/                 # C interpreter for btwA
├── docs/                # English documentation for btwA
├── examples/            # btwA and Python examples
├── tests/               # C interpreter tests
└── extended/            # BFX: Python interpreter, spec, examples, tests
    ├── README.md
    ├── SPEC.md
    ├── bfx.py
    ├── examples/
    └── tests/
```

### الترخيص

Apache License 2.0 — راجع ملف [`LICENSE`](LICENSE).

---

## English

### What is BtwA?

**BtwA** is a small programming-language project with two parts:

1. **btwA** — the original frozen language with exactly **eight commands**:
   `>` `<` `+` `-` `.` `,` `[` `]` and the `.btwa` file extension.
   Its interpreter is written in C and named `btwa`.
2. **BFX (Brainfuck Extended)** — a separate extended language with the same
   eight commands plus symbol-only commands for functions, conditionals,
   arithmetic, a stack, pointer helpers, and imports. It uses `.bfx` files (or
   any file with `--extended`), and its interpreter is written in Python as
   `extended/bfx.py`.

A program runs on a **tape** of cells, a **pointer** named `p` that selects the
current cell, and an **execution position** that walks through commands one
symbol at a time.

- In **btwA**: the tape has **30,000 cells**, each 8-bit (0–255) with wrapping
  arithmetic, and the pointer starts at cell 0. Moving off either end of the
  tape is a runtime error.
- In **BFX**: cells are 8-bit by default or 32-bit with `--cell-size 32`, and
  the tape is **unbounded to the right** (cell 0 is the left edge).

> **Warning:** command symbols written inside comments still execute! If you
> write `+` inside a comment, the language treats it as an extra command.
> Never put command symbols inside comments.

### Hello World

This program works in **btwA** and in **BFX** (both classic and extended
modes):

```bfx
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
```

Output:

```text
Hello World!
```

### The original eight commands

| Symbol | Meaning |
|---|---|
| `>` | Move the pointer one cell to the right. |
| `<` | Move the pointer one cell to the left. |
| `+` | Add 1 to the current cell, wrapping at the maximum. |
| `-` | Subtract 1 from the current cell, wrapping at zero. |
| `.` | Write the current cell as one byte. |
| `,` | Read one input byte into the current cell; store 0 at end of input. |
| `[` | Loop start: if the current cell is 0, jump past the matching `]`. |
| `]` | Loop end: if the current cell is not 0, jump back to the matching `[`. |

Every additional **BFX** command is explained in
[`extended/README.md`](extended/README.md).

**Important difference:** BFX classic mode keeps the same eight commands, but
the BFX tape is unbounded to the right, while the original btwA has a
30,000-cell limit.

### Running the tool

**Original btwA (C):** requires `make` and a C compiler on Linux/macOS, or
`build.bat` on Windows 10/11. From the repository root:

```sh
make
make test
./btwa examples/btwa/hello_world.btwa
```

On Windows:

```bat
build.bat
build.bat test
.\btwa.exe examples\btwa\hello_world.btwa
```

**BFX (Python):** requires Python 3. From the repository root:

```sh
python3 extended/bfx.py extended/examples/08_hello_world.bfx
python3 extended/bfx.py --cell-size 32 program.bfx
python3 extended/tests/run_tests.py
```

### Documentation

- [01 — Introduction](docs/01-intro.md)
- [02 — btwA Language Specification](docs/02-spec.md)
- [03 — How Does btwA Work?](docs/03-how-it-works.md)
- [04 — Examples: Python vs btwA](docs/04-examples.md)
- [05 — Building the Interpreter](docs/05-building-the-interpreter.md)
- [06 — Fixed Decisions](docs/06-decisions.md)
- [Suggested Ideas (not implemented)](docs/ideas.md)
- [BFX README — Egyptian Arabic and English](extended/README.md)
- [BFX Specification](extended/SPEC.md)

### Project layout

```text
BtwA/
├── README.md
├── LICENSE
├── Makefile
├── build.bat
├── src/                 # C interpreter for btwA
├── docs/                # English documentation for btwA
├── examples/            # btwA and Python examples
├── tests/               # C interpreter tests
└── extended/            # BFX: Python interpreter, spec, examples, tests
    ├── README.md
    ├── SPEC.md
    ├── bfx.py
    ├── examples/
    └── tests/
```

### License

Apache License 2.0 — see [`LICENSE`](LICENSE).
