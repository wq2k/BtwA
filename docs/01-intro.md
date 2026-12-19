# Introduction

## What is btwA?

btwA is a very small programming language made of just eight symbols. It is a restatement of the **Brainfuck** language model under a new identity: a new name, a new file extension (`.btwa`), and documentation written from scratch.

btwA is based on the original Brainfuck model, and the idea of the language is credited to its creator, **Urban Müller**. However, btwA's rules are written independently and clearly, and they fix the details that the original specification left open.

## Where did the idea come from? (Brainfuck background)

- **Urban Müller** created Brainfuck in **1993**, aiming to write the smallest possible compiler for it on **Amiga OS 2.0**.
- Sources disagree on the size of that original compiler: **esolangs.org** says **240 bytes**, while **Wikipedia** says **296 bytes**. The difference is small, but it exists between the two sources, and both values are tiny.
- Müller was inspired by the language **FALSE**, whose compiler was **1024 bytes**.
- Brainfuck is considered a simple variant of **P''**, introduced by **Böhm** in **1964**.
- Brainfuck is **Turing complete**; in theory, any program can be written in it despite its tiny command set. That does not mean writing large programs in it is practical or easy.

## Details left open by the original specification

The original Brainfuck specification does not define everything:

- The tape length of **30,000 cells** came from the original implementation, but it is not a mandatory number for every implementation.
- There is no single standard way to handle **end of input (EOF)**.

btwA therefore fixes its own decisions on these points in [Fixed decisions](06-decisions.md) and also includes them in the [Specification](02-spec.md).

## Why does btwA exist?

btwA is a language for learning and experimenting: its rules are smaller than those of most languages, and its core idea can be understood quickly. But we should be honest: btwA's rules take 10 minutes to learn, while writing large programs in it is hard and takes practice. It is not a practical replacement for Python or other general-purpose languages.

## Sources

- https://esolangs.org/wiki/Brainfuck
- https://en.wikipedia.org/wiki/Brainfuck
