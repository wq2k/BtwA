#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Regression tests for bfx.py (run: python3 tests/run_tests.py)."""

import pathlib
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent
BFX = ROOT / "bfx.py"
EXAMPLES = ROOT / "examples"


def run(source, *, extended=True, args=(), stdin=b"", name=None):
    with tempfile.TemporaryDirectory() as directory:
        directory = pathlib.Path(directory)
        filename = name or ("prog.bfx" if extended else "prog.btwa")
        path = directory / filename
        path.write_bytes(source.encode("latin1") if isinstance(source, str)
                         else source)
        command = [sys.executable, str(BFX)] + list(args) + [str(path)]
        return subprocess.run(command, input=stdin, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, cwd=directory)


def run_file(path, *, args=(), stdin=b"", cwd=None):
    command = [sys.executable, str(BFX)] + list(args) + [str(path)]
    return subprocess.run(command, input=stdin, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, cwd=cwd)


passed = 0
failed = 0


def check(label, result, *, out, code=0):
    global passed, failed
    if result.returncode == code and result.stdout == out:
        passed += 1
        print("ok   " + label)
    else:
        failed += 1
        print("FAIL %s: exit %d, stdout %r, stderr %r" % (
            label, result.returncode, result.stdout, result.stderr))


def main():
    A = "+" * 65
    B = "+" * 66

    # The seven specification examples, plus the README Hello World.
    for filename, stdin, expected in [
        ("01_function_prints_ab.bfx", b"", b"AB"),
        ("02_multiply.bfx", b"", b"B"),
        ("03_stack.bfx", b"", b"B"),
        ("04_conditional.bfx", b"x", b"A"),
        ("04_conditional.bfx", b"\x00", b"@"),
        ("04_conditional.bfx", b"", b"@"),
        ("05_copy.bfx", b"", b"A"),
        ("06_swap.bfx", b"", b"A"),
        ("07_compat_classic.btwa", b"", b"A"),
        ("08_hello_world.bfx", b"", b"Hello World!\n"),
    ]:
        label = filename
        if filename.startswith("04"):
            label += " input=%r" % stdin
        check(label, run_file(EXAMPLES / filename, stdin=stdin), out=expected)

    # Mode selection.
    check("classic ignores new symbols",
          run("+.{?}?!:;*%\"'|&~\\", extended=False), out=b"\x01")
    check("--extended enables syntax in .btwa",
          run("++++++>+++++++++++<*.", extended=False, args=["--extended"]),
          out=b"B")
    check("classic truncation of > etc. unchanged",
          run("-.+.", extended=False), out=b"\xff\x00")

    # Cell size and wrapping.
    check("8-bit wrap", run("-.+."), out=b"\xff\x00")
    check("32-bit wrap", run("-.+.", args=["--cell-size", "32"]),
          out=b"\xff\x00")
    check("32-bit division uses full width",
          run("->++++++++++++++++</.", args=["--cell-size", "32"]),
          out=b"\xff")
    check("8-bit division uses 8 bits",
          run("->++++++++++++++++</."), out=b"\x0f")
    check("modulo by zero gives 0", run(A + ">% ."), out=b"\x00")
    check("division by zero gives 0", run(A + ">/ ."), out=b"\x00")
    check("multiplication wraps", run("+" * 20 + ">" + "+" * 20 + "<*."),
          out=b"\x90")
    check("equal gives 1", run("+++++>+++++<=+."), out=b"\x02")
    check("not equal gives 0", run("+++++>++++<=."), out=b"\x00")
    check("end marker is 255 in 8-bit", run("|."), out=b"\xff")
    check("end marker in 32-bit divides as max",
          run("|>++++++++++++++++</.", args=["--cell-size=32"]),
          out=b"\xff")

    # Stack, conditionals, functions, saved position.
    check("stack LIFO and empty pop",
          run(A + "^+^[-]_.[-]_.", extended=False, args=["--extended"]),
          out=b"BA")
    check("conditional true skips else",
          run("+?" + "+" * 64 + ".:" + B + ".;"), out=b"A")
    check("conditional false runs else",
          run("?" + A + ".:" + B + ".;"), out=b"B")
    check("conditional without else, false",
          run("?" + A + ".;"), out=b"")
    check("conditional without else, true",
          run("+?" + "+" * 64 + ".;"), out=b"A")
    check("nested conditional",
          run("+??" + "+" * 64 + ".:...;:...;"), out=b"A")
    check("function call returns pointer to call site",
          run("+{>>>+}!!>>>>."), out=b"\x02")
    check("function redefinition replaces old body",
          run("+{" + A + ".}{" + B + ".}!"), out=b"B")
    check("empty function body", run("+{}!"), out=b"")
    check("saved position is call-scoped",
          run("++++++++[>++++++++<-]>+<+{>'>>+\"}'>>+!\">."), out=b"A")
    check("unknown function is runtime error", run("!"), out=b"", code=3)
    check("quote without save is runtime error", run('"'), out=b"", code=3)
    check("left of cell 0 is runtime error", run("<"), out=b"", code=3)
    check("tape is unbounded right", run(">" * 40000 + "+."), out=b"\x01")

    # Syntax errors: exit 2, no execution.
    for label, source in [
        ("missing ]", "+.["),
        ("unmatched ]", "+.]"),
        ("missing }", "+.{"),
        ("unmatched }", "+.}"),
        ("missing ;", "+.?++"),
        ("extra :", "+.:"),
        ("extra ;", "+.;"),
        ("duplicate :", "?+:+:;"),
        ("mismatched [}", "[}"),
        ("mismatched {]", "{]"),
        ("mismatched ?]", "?]"),
        ("colon inside loop", "?[:];"),
        ("semicolon inside loop", "?[;];"),
    ]:
        check("syntax " + label, run(source), out=b"", code=2)

    # Usage and file errors.
    for label, args in [
        ("no file", []),
        ("extra file", ["a", "b"]),
        ("unknown option", ["--bad"]),
        ("bad cell size", ["--cell-size", "16"]),
        ("missing cell size", ["--cell-size"]),
    ]:
        result = subprocess.run([sys.executable, str(BFX)] + args,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        check("usage " + label, result, out=b"", code=1)
    result = run_file("/definitely/not/a/real/file.bfx")
    check("missing file", result, out=b"", code=1)

    # Imports: relative to importing file, same tape, continuation, and errors.
    with tempfile.TemporaryDirectory() as directory:
        directory = pathlib.Path(directory)
        sub = directory / "sub"
        sub.mkdir()
        (sub / "A").write_bytes(b">+\n")
        main_file = sub / "main.bfx"
        main_file.write_text("+" * 65 + "\\+.")
        check("import shares tape and continues",
              run_file(main_file, cwd=directory), out=b"\x02")

        # Function defined in an imported file, called from main (cross-file).
        (sub / "B").write_text(
            ".>+{" + "+" * 65 + ".<}"
        )
        main_file.write_text("+" * 66 + "\\!>.")
        check("function defined in import called from main",
              run_file(main_file, cwd=directory), out=b"BAA")

        main_file.write_text("+" * 67 + "\\")
        check("missing import is file error",
              run_file(main_file, cwd=directory), out=b"", code=1)

        (sub / "D").write_text("[")
        main_file.write_text("+" * 68 + "\\")
        check("import syntax error", run_file(main_file, cwd=directory),
              out=b"", code=2)

        main_file.write_text("\\")
        check("empty import name is runtime error",
              run_file(main_file, cwd=directory), out=b"", code=3)

    print("%d passed, %d failed, %d total" % (passed, failed,
                                               passed + failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
