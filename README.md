<div align="center">

# btwA

**[العربية](#ar) · [English](#en)**

**⚠️ المشروع لسه جديد · This project is still new**

</div>

---

<a id="ar"></a>

<div dir="rtl">

> **⚠️ المشروع لسه جديد.** لو واجهت أي مشكلة أو لقيت شي ناقص أو تبي ميزة جديدة، قولنا في [Issues](../../issues) أو افتح [Pull Request](../../pulls).

## العربية

**btwA** لغة برمجة صغيرة جدًا، نسخة مستقلة ومحسّنة من مشروع **BrainFK**: مواصفات ثابتة وموثّقة، ومفسّر C خفيف، واختبارات.

### وش هي اللغة؟

البرنامج يشتغل على صف طويل من الخانات (اسمها **خلايا**)، وكل خلية تخزّن رقم. فيه **مؤشر** (سهم) يوضح أي خلية تشتغل عليها الحين، وتحرّكه يمين ويسار بالأوامر.

- عدد الخلايا: 30,000
- كل خلية رقمها من 0 لين 255 (لو زاد عن 255 يرجع 0 ولو نقص عن 0 يصير 255)
- لو المؤشر طلع برا الشريط يوقف البرنامج بخطأ
- أي حرف مو أمر يتجاهله البرنامج

> **انتبه:** الرموز اللي هي أوامر تشتغل حتى لو كتبتها داخل تعليق. لا تكتب `. , + - < > [ ]` في تعليقاتك.

### جدول الرموز الكامل

| الرمز | وش يسوي |
|:---:|---|
| `>` | يحرّك المؤشر خلية لليمين |
| `<` | يحرّك المؤشر خلية لليسار |
| `+` | يزيد رقم الخلية 1 |
| `-` | ينقص رقم الخلية 1 |
| `.` | يطبع رقم الخلية كحرف |
| `,` | يقرأ حرف من المستخدم ويخزّنه في الخلية (لو ما فيه دخل يحط 0) |
| `[` | لو الخلية 0 يتخطى لين `]` |
| `]` | لو الخلية مو 0 يرجع لـ `[` (يكرر الحلقة) |
| `{ ... }` | يسوي دالة (كود تعيد استخدامه)، ورقمها هو رقم الخلية الحالية |
| `!` | يشغّل الدالة اللي رقمها في الخلية الحالية |
| `? ... : ... ;` | شرط: لو الخلية مو 0 يسوي الجزء الأول، وإلا يسوي الجزء الثاني (الجزء الثاني اختياري) |
| `*` | يضرب الخلية الحالية في اللي بعدها، والناتج يرجع في الحالية |
| `/` | يقسم الخلية الحالية على اللي بعدها |
| `%` | باقي القسمة (الحالية على اللي بعدها) |
| `=` | يقارن الخلية الحالية باللي بعدها: 1 لو متساويتين، 0 لو لا |
| `^` | يحط رقم الخلية في المكدّس (مخزن مؤقت) |
| `_` | يطلع آخر رقم من المكدّس ويحطه في الخلية (0 لو فاضي) |
| `'` | يحفظ مكان المؤشر الحالي |
| `"` | يرجّع المؤشر للمكان المحفوظ |
| `\|` | يحط أكبر رقم ممكن في الخلية |
| `&` | ينسخ رقم الخلية الحالية للخلية اللي بعدها (تصير الثنتين نفس الرقم) |
| `~` | يبدّل الرقمين بين الخلية الحالية واللي بعدها |
| `\` | يشغّل ملف ثاني (اسمه مكتوب في الخلايا) |

### البناء والتشغيل

**المتطلبات:** `make` وسلسلة أدوات C على Linux/macOS، أو `build.bat` على Windows 10/11. لا حاجة لأي مكتبات خارجية. التفاصيل في [بناء المفسّر](docs/05-building-the-interpreter.md).

**Linux / macOS**

```sh
make
make test
./btwa examples/btwa/hello_world.bw8
```

**Windows (Command Prompt)**

```bat
build.bat
build.bat test
.\btwa.exe examples\btwa\hello_world.bw8
```

الاستخدام: `btwa file.bw8`. الدخل الخاص بـ `,` يُقرأ من الدخل القياسي.

### التوثيق

| # | المستند | الوصف |
|---|---|---|
| 01 | [مقدمة](docs/01-intro.md) | تعريف سريع باللغة |
| 02 | [مواصفات اللغة](docs/02-spec.md) | القواعد والقرارات الثابتة |
| 03 | [كيف تعمل btwA؟](docs/03-how-it-works.md) | النموذج الذهني والحلقات وتتبع كامل |
| 04 | [أمثلة](docs/04-examples.md) | Python مقابل btwA |
| 05 | [بناء المفسّر](docs/05-building-the-interpreter.md) | خطوات البناء لكل منصة |
| 06 | [القرارات الثابتة](docs/06-decisions.md) | تفاصيل التنفيذ (حجم الشريط، نهاية الدخل، الأخطاء) |

### الترخيص

[Apache License 2.0](LICENSE)

</div>

---

<a id="en"></a>

> **⚠️ This project is still new.** If you run into any problem or find something missing, tell us in [Issues](../../issues) or open a [Pull Request](../../pulls).

## English

**btwA** is a minimal programming language, an independent and improved version of the **BrainFK** project: a fixed and documented specification, a small C interpreter, and a test suite.

### What is it?

A program operates on a long row of **cells**, each storing a number. A **pointer** selects the current cell and is moved left and right by commands.

- Number of cells: 30,000
- Each cell holds a number from 0 to 255 (it wraps around: 255 + 1 is 0 and 0 - 1 is 255)
- Moving the pointer outside the tape stops the program with an error
- Any character that is not a command is ignored

> **Warning:** command symbols inside comments still execute. Never write `. , + - < > [ ]` in comment text.

### Full Symbol Table

| Symbol | Action |
|:---:|---|
| `>` | Move the pointer one cell right |
| `<` | Move the pointer one cell left |
| `+` | Increment the current cell |
| `-` | Decrement the current cell |
| `.` | Output the current cell as a character |
| `,` | Read one character from input (0 at end of input) |
| `[` | If the current cell is 0, jump past the matching `]` |
| `]` | If the current cell is non-zero, jump back to the matching `[` |
| `{ ... }` | Define a function whose ID is the current cell value |
| `!` | Call the function whose ID is the current cell value |
| `? ... : ... ;` | Conditional: run the first part if the cell is non-zero, otherwise the second part (the second part is optional) |
| `*` | Multiply the current cell by the next one, result stored in the current cell |
| `/` | Divide the current cell by the next one |
| `%` | Remainder of the current cell divided by the next one |
| `=` | Compare the current cell with the next one: 1 if equal, otherwise 0 |
| `^` | Push the current cell onto the stack |
| `_` | Pop the stack into the current cell (0 if empty) |
| `'` | Save the current pointer position |
| `"` | Move the pointer to the saved position |
| `\|` | Write the largest possible value into the current cell |
| `&` | Copy the current cell into the next one |
| `~` | Swap the current cell with the next one |
| `\` | Import and run a file (its name is stored in the cells) |

### Build and Run

**Requirements:** `make` and a C toolchain on Linux/macOS, or `build.bat` on Windows 10/11. No external libraries are needed. See [Building the interpreter](docs/05-building-the-interpreter.md).

**Linux / macOS**

```sh
make
make test
./btwa examples/btwa/hello_world.bw8
```

**Windows (Command Prompt)**

```bat
build.bat
build.bat test
.\btwa.exe examples\btwa\hello_world.bw8
```

Usage: `btwa file.bw8`. Input for `,` is read from standard input.

### Documentation

The documentation is written in Arabic.

| # | Document | Description |
|---|---|---|
| 01 | [Introduction](docs/01-intro.md) | Quick introduction |
| 02 | [Specification](docs/02-spec.md) | Language rules and fixed decisions |
| 03 | [How it works](docs/03-how-it-works.md) | Mental model, loops, full trace |
| 04 | [Examples](docs/04-examples.md) | Python vs. btwA |
| 05 | [Building the interpreter](docs/05-building-the-interpreter.md) | Build steps per platform |
| 06 | [Decisions](docs/06-decisions.md) | Implementation details (tape size, end of input, errors) |

### License

[Apache License 2.0](LICENSE)
