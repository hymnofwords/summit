---
id: REF-02.002
title: "How long variables live, and who sees them"
level: L2
book: MC
pages: [206, 231]
---

Three different questions are often mixed up: how **long** does a variable exist (storage duration), **where** can its name be used (scope), and is it the same variable in **another file** (linkage)?

### Four storage durations

| Kind | Begins | Ends | Example |
|---|---|---|---|
| automatic | when the block is entered | when it is left | local variables |
| static | before `main` | at the end of the program | global ones, `static` |
| allocated | `malloc`, `new` | `free`, `delete` | trees, large arrays |
| thread | with the thread | with the thread | `thread_local` |

### Worked example: a counter in a function

`int next(void) { static int n = 0; return ++n; }`

Three calls give 1, 2, 3. The variable `n` is **visible** only in the function, but **lives** through the whole program. The initial value is set only once. Without `static`, each call would give 1.

In contests, this is a trap: with several test cases, `n` keeps its value from the last one.

### Linkage: several files

| Written at file level | Meaning |
|---|---|
| `int x;` | visible to other files |
| `static int x;` | only in this file |
| `extern int x;` | "exists elsewhere" |
| `static void f(void)` | a helper function only for this file |

Two files with their own `int x = 1;` give an error when the program is put together: "multiple definition". Two files with `static int x` have two independent variables.

**In C++:** `const` at file level is local to the file by itself. Variables in header files are written `inline constexpr int N = 100;`. An unnamed `namespace { … }` replaces `static`.

### Headers

A header contains **declarations** ("there is a function `f`"), and a source file contains the **definition**. So that it is not read twice: `#pragma once`, or `#ifndef NAME_H`, `#define NAME_H`, …, `#endif`.

### Where does which kind lie?

Automatic variables lie on the **stack**: fast, but small (often 1 to 8 MB). `int a[3000000];` inside `main` often crashes there. As a global variable it is no problem. See [[LNG-13.03]].

> [!watch] Address of a local variable returned
> `int* f(void) { int x = 5; return &x; }`: `x` no longer exists after the return.

> [!watch] Names that hide each other
> An inner `int n` hides the outer one. The program reads the size into the inner variable, and the outer one stays 0. `-Wshadow` reports it.
