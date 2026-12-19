# BFX — Brainfuck Extended

[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](../LICENSE)

**بالعامية المصرية تحت ↓ · English below ↓**

BFX is a small, symbol-only extension of classic Brainfuck. It keeps the
original eight commands and adds functions, conditionals, arithmetic, a stack,
saved pointer positions, copy/swap helpers, and file imports. The full formal
specification is in [SPEC.md](SPEC.md).

---

## بالعامية المصرية

### يعني إيه BFX؟

**BFX** (اختصار **Brainfuck Extended**) هي نسخة مطوّرة من لغة **Brainfuck**.
فكرتها بسيطة: عندك **شريط** (tape) فيه خلايا (cells) كلها بتبدأ بقيمة `0`،
وعندك **مؤشر** (pointer) اسمه `p` بيبدأ من الخلية رقم `0`.

البرنامج بتاعك عبارة عن رموز بس. الرموز دي بتخلّي المؤشر يتحرك، وتزوّد أو
تنقّص قيم الخلايا، تطبع على الشاشة، تقرا من الدخل، وتعمل حلقات وتفرعات
ودوال. مفيش متغيّرات ولا أرقام ولا حروف بتتكتب كأوامر؛ كل الأوامر رموز.

الأوامر الأصلية الثمانية موجودة زي ما هي:

`>` `<` `+` `-` `.` `,` `[` `]`

وكمان BFX بتضيف أوامر جديدة **كلها رموز** كمان. أي حرف أو رقم أو أي حاجة مش
من الأوامر بيتعامل معاها كأنها تعليق وبتتجاهلها اللغة.

> **خد بالك:** أي رمز أمر مكتوب جوه تعليق بيتنفّذ برضه! يعني لو كتبت `+` جوه
> كومنت، اللغة هتعتبره أمر زيادة. عشان كده بلاش تحط رموز أوامر جوه التعليقات.

### إزاي بتشتغل؟

1. المفسّر بيقرأ ملف البرنامج بايت بايت، ويحتفظ بالأوامر بس، ويسجّل رقم السطر
   ورقم العمود بتاع كل أمر.
2. قبل ما يبدأ التنفيذ، بيتأكد إن كل البلوكات (`[ ]` و`{ }` و`? : ;`) متوازية
   ومتداخلة صح. لو فيه خطأ في الملف الرئيسي، مفيش أي أمر بيتنفّذ.
3. بعد كده يبدأ التنفيذ من أول أمر. المؤشر `p` بيبدأ على الخلية `0`.
4. أي أمر بيغيّر الخلية الحالية أو المؤشر أو مكان التنفيذ حسب وظيفته.

**الشريط والخلايا:**

- كل خلية **8 بت** افتراضيًا: من `0` لـ `255`، والعمليات بتلف (wrap). يعني
  `255 + 1` تبقى `0`، و`0 - 1` تبقى `255`.
- لو استخدمت `--cell-size 32`، الخلية تبقى **32 بت**: من `0` لـ
  `4294967295`، واللف على `2^32`.
- الشريط **مفتوح لليمين**: الخلايا `0`، `1`، `2`، ... ومفيش حد أقصى لليمين.
- الخلية `0` هي أول الشريط. لو حاولت تعمل `<` وإنت واقف على الخلية `0`، ده
  خطأ تشغيل.
- أي خلية لسه متلمستش قيمتها `0`.

**الوضع الكلاسيكي والوضع الموسّع:**

- **الوضع الكلاسيكي (الافتراضي):** الأوامر هي الثمانية الأصلية بس:
  `>` `<` `+` `-` `.` `,` `[` `]`. أي رمز تاني، بما فيه رموز BFX الجديدة،
  بيتعامل معاه كتعليق.
- **الوضع الموسّع:** بيتفعّل تلقائيًا لو امتداد الملف `.bfx` (بحروف كبيرة أو
  صغيرة)، أو لو استخدمت الخيار `--extended`.

### Hello World

البرنامج ده هو أول برنامج في اللغة: بيطبع `Hello World!` وبعده سطر جديد. شغّال
في الوضعين الكلاسيكي والموسّع:

```bfx
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
```

الناتج:

```text
Hello World!
```

نفس البرنامج موجود في الملف
[`examples/08_hello_world.bfx`](examples/08_hello_world.bfx).

### إزاي تشغّل المفسّر؟

محتاج Python 3. من جذر المشروع:

```sh
python3 extended/bfx.py extended/examples/08_hello_world.bfx
python3 extended/bfx.py --extended program.btwa
python3 extended/bfx.py --cell-size 32 program.bfx
python3 extended/tests/run_tests.py
```

- الخيار `--extended` بيفعّل الوضع الموسّع لأي ملف مهما كان امتداده.
- الخيار `--cell-size 32` بيخلّي الخلايا 32 بت. القيمة الافتراضية `8`.
- تقدر تكتب الخيارات قبل اسم الملف أو بعده، و`--` بتوقف قراءة الخيارات.

### الأوامر الأصلية الثمانية

| الرمز | بيعمل إيه |
|---|---|
| `>` | بيحرّك المؤشر خلية واحدة لليمين. |
| `<` | بيحرّك المؤشر خلية واحدة للشمال. لو إنت على الخلية `0`، ده خطأ تشغيل. |
| `+` | بيزوّد قيمة الخلية الحالية بواحد، مع اللف عند الحد الأقصى. |
| `-` | بينقّص قيمة الخلية الحالية بواحد، مع اللف عند الصفر. |
| `.` | بيطبع الخلية الحالية كبايت واحد (أقل 8 بتات في وضع 32 بت). |
| `,` | بيقرا بايت واحد من الدخل ويخزّنه في الخلية الحالية. لو الدخل خلص، بيخزّن `0`. |
| `[` | بداية حلقة تكرار. لو الخلية الحالية `0`، بينط للي بعد الـ `]` المطابق. |
| `]` | نهاية الحلقة. لو الخلية الحالية مش `0`، بيرجع لأول الـ `[` المطابق. |

الحلقات ممكن تتداخل. الحلقة الفاضية `[]` بتتخطّى لو الخلية `0`، وبتفضل
تدور للأبد لو الخلية مش `0`.

### أوامر BFX الإضافية

دي كلها أوامر بتشتغل في الوضع الموسّع بس:

| الرمز | بيعمل إيه |
|---|---|
| `{ ... }` | بيعرّف دالة (function) رقمها هو قيمة الخلية الحالية. جسم الدالة بين `{` و`}` بيتخطّاه المفسّر وقت التعريف، والمؤشر مايتحركش. لو عرّفت دالة بنفس الرقم تاني، الجديدة بتحل محل القديمة. |
| `!` | بينادي الدالة اللي رقمها قيمة الخلية الحالية. التنفيذ يبدأ من المؤشر `p + 1` على نفس الشريط. لما الدالة تخلص، المؤشر يرجع لـ `p` بتاع مكان النداء، والتكملة بتحصل بعد `!`. لو الدالة مش متعرّفة، ده خطأ تشغيل. |
| `? A : B ;` | شرط: لو الخلية الحالية مش `0`، ينفّذ `A`. لو `0`، ينفّذ `B`. جزء `: B` اختياري؛ `? A ;` ينفّذ `A` لو الخلية مش صفر، ويسكت لو صفر. الفروع الفاضية مسموحة. |
| `*` | بيضرب قيمة الخلية الحالية في قيمة الخلية اللي بعدها (`p + 1`)، ويحط الناتج في الخلية الحالية، مع اللف حسب حجم الخلية. |
| `/` | قسمة صحيحة (unsigned) لقيمة الخلية الحالية على قيمة `p + 1`، والناتج في الخلية الحالية. لو اللي بعدها `0`، الناتج `0`. |
| `%` | باقي القسمة (modulo) بين الخلية الحالية واللي بعدها، والناتج في الخلية الحالية. لو اللي بعدها `0`، الناتج `0`. |
| `=` | مقارنة: بيحط `1` في الخلية الحالية لو قيمتها تساوي قيمة `p + 1`، وغير كده بيحط `0`. |
| `^` | بيدفع (push) قيمة الخلية الحالية على المكدّس (stack). |
| `_` | بيسحب (pop) آخر قيمة من المكدّس ويحطها في الخلية الحالية. لو المكدّس فاضي، بيحط `0`. |
| `'` | بيحفظ مكان المؤشر الحالي في خانة الحفظ (saved position slot) بتاعة السياق الحالي. |
| `"` | بيرجّع المؤشر للمكان المحفوظ في الخانة دي. لو مفيش مكان محفوظ، ده خطأ تشغيل. |
| `\|` | بيحط أكبر قيمة ممكنة للخلية: `255` في وضع 8 بت، و`4294967295` في وضع 32 بت. |
| `&` | بينسخ قيمة الخلية الحالية إلى الخلية اللي بعدها (`p + 1`)، من غير ما يغيّر الخلية الحالية أو المؤشر. |
| `~` | بيبدّل (swap) قيمة الخلية الحالية مع قيمة `p + 1`، من غير ما يغيّر المؤشر. |
| `\` | بيستورد ملف ويشغّله على نفس الشريط. بيقرا اسم الملف من الخلايا بداية من `p` لحد أول خلية قيمتها `0` (كل خلية بتساهم بأقل 8 بتات كبايت من الاسم). المسار النسبي بيتحسب بالنسبة لمجلد الملف اللي فيه `\`، مش مجلد التشغيل. الملف المستورد بيتشغّل في الوضع الموسّع، وبيشارك نفس الشريط والمكدّس وجدول الدوال. لما يخلص، التنفيذ بيكمّل بعد `\` والمؤشر فاضل مكان ما الملف المستورد سابه. لو الاسم فاضي، ده خطأ تشغيل. |

### تفاصيل مهمة

- **التعريف والاستدعاء:** التعريف `{ ... }` مش بيشتغل غير لما التنفيذ يوصل
  للـ `{`. يعني تعريف جوه فرع مش هيتنفّذ، أو جوه دالة مش هتتنادى، مش بيتعرّف.
  لما `!` ينادي دالة، الدالة بتبدأ من `p + 1` وبتشوف نفس الشريط ونفس المكدّس
  ونفس جدول الدوال. تقدر تنادي الدالة نفسها (recursion).
- **خانة الحفظ:** كل نداء دالة وكل ملف مستورد بياخد خانة حفظ مستقلة بتبدأ
  فاضية. خانة حفظ المتصل بتتحفظ وترجع تاني بعد الخروج. `"` من غير `'` في نفس
  السياق = خطأ تشغيل.
- **الدوال المشتركة:** الدوال اللي بتتعريف في ملف مستورد تقدر تنادي عليها من
  الملف الأصلي، والدوال اللي في الملف الأصلي تقدر تنادي عليها من الملف المستورد.
- **البلوكات والتداخل:** `[ ]` و`{ }` و`? : ;` ممكن تتداخل. كل قافل لازم يطابق
  أقرب فاتح ليه. `:` و`;` لازم يكونوا تابعين لأقرب `?` مفتوح؛ ولو فيه بلوك تاني
  فاتح في النص، ده يعتبر تداخل غلط. الأقواس والرموز غير المتطابقة بتطلع خطأ
  واضح فيه اسم الملف ورقم السطر ورقم العمود.
- **التحليل قبل التنفيذ:** كل البلوكات في الملف بتتحلل قبل التنفيذ، حتى اللي
  جوه جسم دالة أو فرع مش هيتنفّذ. خطأ في البلوكات في الملف الرئيسي معناه مفيش
  أي أمر هيتنفّذ.
- **الاستيراد:** الملف المستورد بيتحلل في الوضع الموسّع دايمًا. لو الملف مش
  موجود أو مش مقروء، خطأ قراءة. لو فيه خطأ بلوكات، الخطأ بيشاور على الملف
  المستورد. الاستيراد بيقدر يستورد ملفات تانية، والمؤشر مش بيرجع تلقائيًا بعد
  ما الملف المستورد يخلص.

### رموز الخروج

| الرمز | معناه |
|---|---|
| `0` | نجاح. |
| `1` | خطأ استخدام (مثل خيار غلط أو عدد ملفات غلط) أو خطأ قراءة ملف رئيسي/مستورد. |
| `2` | خطأ في البلوكات/الأقواس. |
| `3` | خطأ تشغيل: خروج شمال الخلية `0`، دالة غير معروفة، `"` من غير `'`، أو اسم ملف استيراد فاضي. |

المخرجات اللي اتكتبت قبل أي خطأ تشغيل أو استيراد بتفضل موجودة.

### فرق مهم عن btwA القديمة

الوضع الكلاسيكي في BFX بيشغّل الأوامر الثمانية بنفس فكرتها، لكن فيه فرق واحد
مقصود: **btwA القديمة كان عندها حد 30,000 خلية**، بينما **BFX شريطه مفتوح
لليمين**. فلو بتشغّل برنامج btwA قديم على BFX، خد بالك من الفرق ده.

### أمثلة سريعة

| البرنامج | الناتج | الفكرة |
|---|---|---|
| `++++++>+++++++++++<*.` | `B` | ضرب 6 × 11 = 66 |
| `++++++++[>++++++++<-]>+&>.` | `A` | نسخ الخلية الحالية للي بعدها |
| `++++++++[>++++++++<-]>+>++<~>.` | `A` | تبديل الخليتين |
| `+{.+}>>++++++++[<++++++++>-]<+<!!` | `AB` | تعريف دالة واستدعاؤها مرتين |

فيه أمثلة كاملة في مجلد [`examples/`](examples/)، واختبارات في
[`tests/run_tests.py`](tests/run_tests.py).

### الترخيص

المشروع ده مرخّص تحت **Apache License 2.0**. راجع ملف
[`LICENSE`](../LICENSE) للنص الكامل.

---

## English

### What is BFX?

**BFX** (short for **Brainfuck Extended**) is an extended version of
**Brainfuck**. You get a **tape** of cells that all start at `0`, and a
**pointer** named `p` that starts at cell `0`.

A program is made of symbols only. The symbols move the pointer, increment or
decrement cells, print output, read input, and run loops, conditionals, and
functions. There are no variables, numbers, or letters in the command set —
every command is a symbol.

The original eight Brainfuck commands are unchanged:

`>` `<` `+` `-` `.` `,` `[` `]`

BFX adds more symbol-only commands. Any character, digit, or other byte that
is not a command is treated as a comment and ignored.

> **Warning:** command symbols inside comments still execute! If you write `+`
> inside a comment, the language treats it as an extra command. Do not put
> command symbols inside comments.

### How it works

1. The interpreter reads the program file byte by byte and keeps only command
   symbols, recording the line and column of each one.
2. Before execution, it checks that all blocks (`[ ]`, `{ }`, and `? : ;`) are
   balanced and properly nested. A block error in the main file means nothing
   runs.
3. Execution starts at the first command. The pointer `p` starts at cell `0`.
4. Each command changes the current cell, the pointer, or the execution
   position according to its job.

**Tape and cells:**

- Each cell is **8 bits** by default: values `0..255`, with wrapping
  arithmetic. So `255 + 1` becomes `0`, and `0 - 1` becomes `255`.
- `--cell-size 32` selects **32-bit** cells: values `0..4294967295`, wrapping
  modulo `2^32`.
- The tape is **unbounded to the right**: cells `0`, `1`, `2`, ... with no
  maximum index.
- Cell `0` is the left edge. Executing `<` while at cell `0` is a runtime
  error.
- Any cell that has not been touched yet is `0`.

**Classic mode and extended mode:**

- **Classic mode (default):** only the original eight commands are active:
  `>` `<` `+` `-` `.` `,` `[` `]`. Every other byte, including all BFX
  symbols, is a comment.
- **Extended mode:** enabled automatically when the filename ends in `.bfx`
  (case-insensitive), or when `--extended` is passed.

### Hello World

This is the first program in the language. It prints `Hello World!` followed
by a newline. It works in both classic and extended modes:

```bfx
++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.
```

Output:

```text
Hello World!
```

The same program is in
[`examples/08_hello_world.bfx`](examples/08_hello_world.bfx).

### Running the interpreter

You need Python 3. From the repository root:

```sh
python3 extended/bfx.py extended/examples/08_hello_world.bfx
python3 extended/bfx.py --extended program.btwa
python3 extended/bfx.py --cell-size 32 program.bfx
python3 extended/tests/run_tests.py
```

- `--extended` enables extended mode for any file, regardless of extension.
- `--cell-size 32` selects 32-bit cells. The default is `8`.
- Options may appear before or after the file name, and `--` ends option
  parsing.

### The original eight commands

| Symbol | Meaning |
|---|---|
| `>` | Move the pointer one cell to the right. |
| `<` | Move the pointer one cell to the left. At cell `0`, this is a runtime error. |
| `+` | Add `1` to the current cell, wrapping at the cell maximum. |
| `-` | Subtract `1` from the current cell, wrapping at `0`. |
| `.` | Write the current cell as one byte (the low 8 bits in 32-bit mode). |
| `,` | Read one byte of input into the current cell. At end of input, store `0`. |
| `[` | Start a loop. If the current cell is `0`, jump to just after the matching `]`. |
| `]` | End a loop. If the current cell is not `0`, jump back to the matching `[`. |

Loops may be nested. An empty loop `[]` is skipped when the current cell is
`0`, and runs forever when it is not `0`.

### BFX extended commands

All of these commands are active in extended mode only:

| Symbol | Meaning |
|---|---|
| `{ ... }` | Define a function whose ID is the current cell value. The body between `{` and `}` is skipped during definition, and the pointer does not move. A later definition with the same ID replaces the earlier one. |
| `!` | Call the function whose ID is the current cell value. Execution starts at pointer `p + 1` on the same tape. When the function ends, control returns to the caller with the pointer restored to the call-site `p` and execution continues after `!`. Calling an undefined ID is a runtime error. |
| `? A : B ;` | Conditional: if the current cell is nonzero, run `A`; otherwise run `B`. The `: B` part is optional; `? A ;` runs `A` when nonzero and does nothing when zero. Empty branches are allowed. |
| `*` | Multiply the current cell by cell `p + 1`, storing the wrapped product in the current cell. |
| `/` | Unsigned integer division of the current cell by cell `p + 1`, storing the result in the current cell. Division by zero gives `0`. |
| `%` | Unsigned remainder of the current cell divided by cell `p + 1`, storing the result in the current cell. Remainder by zero gives `0`. |
| `=` | Set the current cell to `1` if it equals cell `p + 1`, otherwise `0`. |
| `^` | Push the current cell value onto the data stack. |
| `_` | Pop the data stack into the current cell; `0` if the stack is empty. |
| `'` | Save the current pointer position in the current context's saved-position slot. |
| `"` | Move the pointer to the saved position. If no position is saved, this is a runtime error. |
| `\|` | Write the maximum cell value: `255` in 8-bit mode, `4294967295` in 32-bit mode. |
| `&` | Copy the current cell to cell `p + 1`; the current cell and pointer are unchanged. |
| `~` | Swap the current cell with cell `p + 1`; the pointer is unchanged. |
| `\` | Import and run a file on the same tape. The name is read from cells starting at `p` until the first cell whose full value is `0`; each preceding cell contributes its low 8 bits as one filename byte. A relative name is resolved against the directory of the file containing `\`, not the working directory. The imported file runs in extended mode and shares the tape, stack, and function table. When it ends, execution continues after `\` with the pointer wherever the imported file left it. An empty name is a runtime error. |

### Important details

- **Definitions and calls:** `{ ... }` defines a function only when execution
  reaches `{`. A definition inside an unexecuted branch or an uncalled
  function does not create anything. A call starts at `p + 1` and shares the
  same tape, data stack, and function table. Recursive calls are allowed.
- **Saved-position slot:** each function call and each imported file gets its
  own slot, initially unset. The caller's slot is saved and restored on
  return. Using `"` without a previous `'` in the same context is a runtime
  error.
- **Shared functions:** functions defined in an imported file can be called
  from the importer, and functions defined in the importer can be called from
  the imported file.
- **Blocks and nesting:** `[ ]`, `{ }`, and `? : ;` may nest. Each closing
  symbol must match the nearest opening block. `:` and `;` must belong to the
  nearest open `?`; if another block is open inside it, that block must close
  first. Mismatched or unmatched brackets produce a clear error with the file,
  line, and column.
- **Parsing before execution:** all blocks are parsed before execution starts,
  including blocks inside function bodies and unselected branches. A block
  error in the main file means nothing is executed.
- **Imports:** imported files are always parsed in extended mode. A missing or
  unreadable file is a file-read error. A block error points to the imported
  file. Imports may themselves import files, and the pointer is not restored
  automatically when an import ends.

### Exit codes

| Code | Meaning |
|---|---|
| `0` | Success. |
| `1` | Usage error (bad option or wrong number of files) or a main/imported file-read error. |
| `2` | Block/bracket syntax error. |
| `3` | Runtime error: pointer moved left of cell `0`, unknown function, `"` with no saved position, or an empty import filename. |

Output written before a runtime or import error is kept.

### Important difference from the original btwA

Classic mode keeps the original eight commands, but there is one deliberate
difference: **the original btwA had a 30,000-cell tape limit**, while **BFX
has an unbounded tape to the right**. Keep that in mind when running older
btwA programs on BFX.

### Quick examples

| Program | Output | Idea |
|---|---|---|
| `++++++>+++++++++++<*.` | `B` | Multiply 6 × 11 = 66 |
| `++++++++[>++++++++<-]>+&>.` | `A` | Copy the current cell to the next cell |
| `++++++++[>++++++++<-]>+>++<~>.` | `A` | Swap two cells |
| `+{.+}>>++++++++[<++++++++>-]<+<!!` | `AB` | Define a function and call it twice |

More complete examples are in [`examples/`](examples/), and the regression
tests are in [`tests/run_tests.py`](tests/run_tests.py).

### License

This project is licensed under the **Apache License 2.0**. See
[`LICENSE`](../LICENSE) for the full text.

---

## License / الترخيص

Apache License 2.0. See [`../LICENSE`](../LICENSE).

مرخّص تحت **Apache License 2.0**. راجع [`../LICENSE`](../LICENSE).
