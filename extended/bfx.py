#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Interpreter for Brainfuck Extended (BFX).

Usage:
    python3 bfx.py [--extended] [--cell-size 8|32] FILE

Classic mode is the default. Extended mode is enabled by --extended or by a
filename ending in .bfx.
"""

import os
import sys

EXIT_OK = 0
EXIT_USAGE = 1
EXIT_SYNTAX = 2
EXIT_RUNTIME = 3

CLASSIC_COMMANDS = frozenset("><+-.,[]")
EXTENDED_COMMANDS = CLASSIC_COMMANDS | frozenset("{}!?:;*/%=^_'\"|&~\\")

USAGE = "usage: bfx.py [--extended] [--cell-size 8|32] FILE"


class BfxError(Exception):
    def __init__(self, code, message):
        super().__init__(message)
        self.code = code
        self.message = message


class UsageError(Exception):
    pass


class Token:
    __slots__ = ("ch", "line", "column")

    def __init__(self, ch, line, column):
        self.ch = ch
        self.line = line
        self.column = column


class Program:
    __slots__ = (
        "path",
        "tokens",
        "loop",
        "brace",
        "cond_colon",
        "cond_end",
        "colon_target",
    )

    def __init__(self, path, tokens, loop, brace, cond_colon, cond_end,
                 colon_target):
        self.path = path
        self.tokens = tokens
        self.loop = loop
        self.brace = brace
        self.cond_colon = cond_colon
        self.cond_end = cond_end
        self.colon_target = colon_target


class Frame:
    __slots__ = (
        "program",
        "pc",
        "end",
        "kind",
        "return_pc",
        "return_saved",
        "call_p",
        "saved",
    )

    def __init__(self, program, pc, end, kind, return_pc=None,
                 return_saved=None, call_p=None, saved=None):
        self.program = program
        self.pc = pc
        self.end = end
        self.kind = kind
        self.return_pc = return_pc
        self.return_saved = return_saved
        self.call_p = call_p
        self.saved = saved


def location(path, token):
    return "%s:%d:%d" % (path, token.line, token.column)


def syntax_error(program_path, token, message):
    return BfxError(EXIT_SYNTAX, "%s: %s" % (location(program_path, token),
                                             message))


def parse_program(path, data, extended):
    allowed = EXTENDED_COMMANDS if extended else CLASSIC_COMMANDS
    tokens = []
    line = 1
    column = 1

    for byte in data:
        ch = chr(byte)
        if ch in allowed:
            tokens.append(Token(ch, line, column))
        if ch == "\n":
            line += 1
            column = 1
        else:
            column += 1

    loop = {}
    brace = {}
    cond_colon = {}
    cond_end = {}
    colon_target = {}
    stack = []  # entries: [kind, token_index, colon_index_or_None]

    for index, token in enumerate(tokens):
        ch = token.ch
        if ch in "[{?":
            stack.append([ch, index, None])
        elif ch in "]}":
            opener = "[" if ch == "]" else "{"
            if not stack:
                raise syntax_error(path, token, "unmatched '%s'" % ch)
            kind, open_index, unused = stack[-1]
            if kind != opener:
                open_token = tokens[open_index]
                raise syntax_error(
                    path,
                    token,
                    "mismatched '%s'; expected '%s' to close '%s' opened at "
                    "line %d, column %d" % (
                        ch, "]" if kind == "[" else "}" if kind == "{" else ";",
                        kind, open_token.line, open_token.column,
                    ),
                )
            stack.pop()
            if ch == "]":
                loop[open_index] = index
                loop[index] = open_index
            else:
                brace[open_index] = index
                brace[index] = open_index
        elif ch == ":":
            if not stack or stack[-1][0] != "?":
                raise syntax_error(
                    path, token,
                    "misplaced ':'; ':' must belong to the nearest open '?'",
                )
            if stack[-1][2] is not None:
                open_token = tokens[stack[-1][1]]
                raise syntax_error(
                    path,
                    token,
                    "duplicate ':' for '?' opened at line %d, column %d" % (
                        open_token.line, open_token.column,
                    ),
                )
            stack[-1][2] = index
            cond_colon[stack[-1][1]] = index
        elif ch == ";":
            if not stack or stack[-1][0] != "?":
                if stack:
                    open_kind, open_index, unused = stack[-1]
                    open_token = tokens[open_index]
                    expected = {"[": "]", "{": "}", "?": ";"}[open_kind]
                    message = (
                        "mismatched ';'; expected '%s' to close '%s' opened "
                        "at line %d, column %d" % (
                            expected, open_kind, open_token.line,
                            open_token.column,
                        )
                    )
                else:
                    message = "unmatched ';'"
                raise syntax_error(path, token, message)
            question_index = stack[-1][1]
            colon_index = stack[-1][2]
            stack.pop()
            cond_end[question_index] = index
            if colon_index is not None:
                colon_target[colon_index] = index + 1

    if stack:
        kind, open_index, unused = stack[-1]
        open_token = tokens[open_index]
        closer = {"[": "]", "{": "}", "?": ";"}[kind]
        raise syntax_error(
            path,
            open_token,
            "missing '%s' for '%s' opened at line %d, column %d" % (
                closer, kind, open_token.line, open_token.column,
            ),
        )

    return Program(path, tokens, loop, brace, cond_colon, cond_end,
                   colon_target)


class Machine:
    def __init__(self, bits, stdin, stdout):
        self.mask = (1 << bits) - 1
        self.max_cell = self.mask
        self.tape = [0]
        self.p = 0
        self.functions = {}
        self.stack = []
        self.stdin = stdin
        self.stdout = stdout

    def ensure(self, index):
        if index >= len(self.tape):
            self.tape.extend([0] * (index + 1 - len(self.tape)))

    def cell(self, index):
        self.ensure(index)
        return self.tape[index]

    def set_cell(self, index, value):
        self.ensure(index)
        self.tape[index] = value & self.mask

    def write_byte(self, value):
        self.stdout.write(bytes((value & 0xFF,)))

    def read_byte(self):
        self.stdout.flush()
        data = self.stdin.read(1)
        return data[0] if data else 0

    def runtime_error(self, program, pc, message):
        token = program.tokens[pc]
        return BfxError(
            EXIT_RUNTIME,
            "%s: runtime error: %s" % (location(program.path, token), message),
        )

    def import_program(self, frame, pc):
        program = frame.program
        index = self.p
        name_bytes = bytearray()
        while True:
            value = self.cell(index)
            if value == 0:
                break
            name_bytes.append(value & 0xFF)
            index += 1

        if not name_bytes:
            raise self.runtime_error(
                program, pc,
                "cannot import an empty file name",
            )

        name = os.fsdecode(bytes(name_bytes))
        base = os.path.dirname(os.path.abspath(program.path))
        target = name if os.path.isabs(name) else os.path.join(base, name)
        try:
            with open(target, "rb") as handle:
                data = handle.read()
        except (OSError, ValueError) as exc:
            raise BfxError(
                EXIT_USAGE,
                "%s: cannot read import file '%s': %s" % (
                    location(program.path, program.tokens[pc]),
                    name, getattr(exc, "strerror", None) or str(exc),
                ),
            )

        imported = parse_program(target, data, extended=True)
        return Frame(
            program=imported,
            pc=0,
            end=len(imported.tokens),
            kind="import",
            return_pc=pc + 1,
            return_saved=frame.saved,
            call_p=None,
            saved=None,
        )

    def run(self, main_program):
        frames = [Frame(
            program=main_program,
            pc=0,
            end=len(main_program.tokens),
            kind="main",
            saved=None,
        )]

        while frames:
            frame = frames[-1]
            program = frame.program

            if frame.pc >= frame.end:
                if frame.kind == "main":
                    break
                frames.pop()
                parent = frames[-1]
                parent.pc = frame.return_pc
                parent.saved = frame.return_saved
                if frame.kind == "function":
                    self.p = frame.call_p
                continue

            pc = frame.pc
            token = program.tokens[pc]
            ch = token.ch

            if ch == ">":
                self.p += 1
                frame.pc = pc + 1
            elif ch == "<":
                if self.p == 0:
                    raise self.runtime_error(
                        program, pc, "pointer moved left of cell 0",
                    )
                self.p -= 1
                frame.pc = pc + 1
            elif ch == "+":
                self.set_cell(self.p, self.cell(self.p) + 1)
                frame.pc = pc + 1
            elif ch == "-":
                self.set_cell(self.p, self.cell(self.p) - 1)
                frame.pc = pc + 1
            elif ch == ".":
                self.write_byte(self.cell(self.p))
                frame.pc = pc + 1
            elif ch == ",":
                self.set_cell(self.p, self.read_byte())
                frame.pc = pc + 1
            elif ch == "[":
                if self.cell(self.p) == 0:
                    frame.pc = program.loop[pc] + 1
                else:
                    frame.pc = pc + 1
            elif ch == "]":
                if self.cell(self.p) != 0:
                    frame.pc = program.loop[pc]
                else:
                    frame.pc = pc + 1
            elif ch == "{":
                function_id = self.cell(self.p)
                close = program.brace[pc]
                self.functions[function_id] = (program, pc + 1, close)
                frame.pc = close + 1
            elif ch == "!":
                function_id = self.cell(self.p)
                target = self.functions.get(function_id)
                if target is None:
                    raise self.runtime_error(
                        program, pc, "unknown function %d" % function_id,
                    )
                target_program, body_start, close = target
                call_p = self.p
                frames.append(Frame(
                    program=target_program,
                    pc=body_start,
                    end=close,
                    kind="function",
                    return_pc=pc + 1,
                    return_saved=frame.saved,
                    call_p=call_p,
                    saved=None,
                ))
                self.p = call_p + 1
            elif ch == "?":
                if self.cell(self.p) != 0:
                    frame.pc = pc + 1
                else:
                    colon = program.cond_colon.get(pc)
                    if colon is not None:
                        frame.pc = colon + 1
                    else:
                        frame.pc = program.cond_end[pc] + 1
            elif ch == ":":
                frame.pc = program.colon_target[pc]
            elif ch == ";":
                frame.pc = pc + 1
            elif ch == "*":
                left = self.cell(self.p)
                right = self.cell(self.p + 1)
                self.set_cell(self.p, left * right)
                frame.pc = pc + 1
            elif ch == "/":
                left = self.cell(self.p)
                right = self.cell(self.p + 1)
                self.set_cell(self.p, 0 if right == 0 else left // right)
                frame.pc = pc + 1
            elif ch == "%":
                left = self.cell(self.p)
                right = self.cell(self.p + 1)
                self.set_cell(self.p, 0 if right == 0 else left % right)
                frame.pc = pc + 1
            elif ch == "=":
                equal = self.cell(self.p) == self.cell(self.p + 1)
                self.set_cell(self.p, 1 if equal else 0)
                frame.pc = pc + 1
            elif ch == "^":
                self.stack.append(self.cell(self.p))
                frame.pc = pc + 1
            elif ch == "_":
                value = self.stack.pop() if self.stack else 0
                self.set_cell(self.p, value)
                frame.pc = pc + 1
            elif ch == "'":
                frame.saved = self.p
                frame.pc = pc + 1
            elif ch == '"':
                if frame.saved is None:
                    raise self.runtime_error(
                        program, pc, "no saved position; use ' before \"",
                    )
                self.p = frame.saved
                frame.pc = pc + 1
            elif ch == "|":
                self.set_cell(self.p, self.max_cell)
                frame.pc = pc + 1
            elif ch == "&":
                self.set_cell(self.p + 1, self.cell(self.p))
                frame.pc = pc + 1
            elif ch == "~":
                left = self.cell(self.p)
                right = self.cell(self.p + 1)
                self.set_cell(self.p, right)
                self.set_cell(self.p + 1, left)
                frame.pc = pc + 1
            elif ch == "\\":
                frames.append(self.import_program(frame, pc))
            else:
                # Only original commands are present in classic mode, so this
                # branch is reachable only for an unhandled extended symbol.
                raise self.runtime_error(
                    program, pc, "unsupported command '%s'" % ch,
                )


def parse_cell_size(value):
    if value == "8":
        return 8
    if value == "32":
        return 32
    raise UsageError("--cell-size must be 8 or 32")


def parse_args(argv):
    extended = False
    bits = 8
    files = []
    end_options = False
    index = 0

    while index < len(argv):
        arg = argv[index]
        if not end_options and arg == "--":
            end_options = True
        elif not end_options and arg == "--extended":
            extended = True
        elif not end_options and arg == "--cell-size":
            if index + 1 >= len(argv):
                raise UsageError("--cell-size requires 8 or 32")
            index += 1
            bits = parse_cell_size(argv[index])
        elif not end_options and arg.startswith("--cell-size="):
            bits = parse_cell_size(arg.split("=", 1)[1])
        elif not end_options and arg.startswith("-") and arg != "-":
            raise UsageError("unknown option '%s'" % arg)
        else:
            files.append(arg)
        index += 1

    if len(files) != 1:
        raise UsageError("expected exactly one program file")
    return files[0], extended, bits


def main(argv):
    try:
        path, extended, bits = parse_args(argv)
    except UsageError as exc:
        sys.stderr.write("bfx.py: %s\n%s\n" % (exc, USAGE))
        return EXIT_USAGE

    if path.lower().endswith(".bfx"):
        extended = True

    try:
        try:
            with open(path, "rb") as handle:
                data = handle.read()
        except OSError as exc:
            raise BfxError(
                EXIT_USAGE,
                "cannot read file '%s': %s" % (
                    path, exc.strerror or str(exc),
                ),
            )

        program = parse_program(path, data, extended)
        machine = Machine(bits, sys.stdin.buffer, sys.stdout.buffer)
        machine.run(program)
        sys.stdout.buffer.flush()
        return EXIT_OK
    except BfxError as exc:
        try:
            sys.stdout.buffer.flush()
        except OSError:
            pass
        sys.stderr.write("bfx.py: %s\n" % exc.message)
        return exc.code


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
