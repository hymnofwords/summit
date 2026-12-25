---
id: CMP-01.01
title: "The compilation pipeline, end to end"
level: L1
hard: false
prereqs: ["ARC-01"]
cues: ["compilation pipeline", "frontend", "middle-end", "backend", "IR", "intermediate representation", "M times N problem", "lexing", "parsing", "semantic analysis", "optimisation", "code generation"]
---

> [!story] From a raw sentence to assembly-line instructions
> Nobody translates a complex novel straight into a completely different alphabet, grammar, and cultural idiom inside a single breathless step. A compiler refuses to do that either. Instead, it passes the program down an assembly line of small, single-purpose representations—each stripping away surface clutter until only bare machine instructions remain.

Every classic optimising compiler splits into **three major regions** divided by clean data-structure boundaries:

1. **Frontend** (source-language specific, CPU-agnostic): lexing, parsing, name resolution, type checking. Rejects invalid programs with diagnostics and produces a typed tree or high-level IR.
2. **Middle-end** (mostly language- and CPU-agnostic): lowers to **intermediate representation (IR)**, analyses control flow and data flow, and runs machine-independent optimisations (constant folding, dead-code elimination, inlining, loop transformations).
3. **Backend** (CPU-specific, language-agnostic): instruction selection, register allocation, instruction scheduling, and binary/assembly emission.

![End-to-end compiler pipeline from source code through lexer, parser, AST, semantic IR, optimiser, and codegen to machine code](img/overview.svg)

### Why the middle-end exists: solving the $M \times N$ problem

Suppose there are $M$ programming languages (C, C++, Rust, Swift, Julia, Fortran...) and $N$ target architectures (x86-64, ARM64, RISC-V, WebAssembly, GPU PTX...).

- Without a shared IR, supporting every pair requires **$M \times N$ separate compilers** (e.g. $6 \times 5 = 30$).
- With a shared IR (such as **LLVM IR**, GCC's GIMPLE/RTL, or WebAssembly), each language writes *one* frontend emitting IR and each architecture writes *one* backend consuming IR—only **$M + N$ components** (e.g. $6 + 5 = 11$)!

### Tracing one line through every stage

Watch `x = a + b * 2` transform step by step (assuming `a`, `b`, `x` are 64-bit integers):

**1. Source characters:**
```text
x = a + b * 2
```

**2. Lexer ([[CMP-02]]) → token stream** (whitespace stripped, characters grouped into meaningful words):
```text
[IDENT("x"), EQ, IDENT("a"), PLUS, IDENT("b"), STAR, INT(2)]
```

**3. Parser ([[CMP-03]]) → Abstract Syntax Tree (AST)** (operator precedence respected: `*` binds tighter than `+`):
```text
Assign(
    target = Var("x"),
    value  = Add(Var("a"), Mul(Var("b"), LitInt(2)))
)
```

**4. Semantic & type checker ([[CMP-04]]) → typed AST** (names resolved to storage slots/symbols; types verified compatible):
```text
Assign(sym#3: i64, Add:i64(sym#1: i64, Mul:i64(sym#2: i64, LitInt:i64(2))))
```

**5. IR lowering + optimiser ([[CMP-05]]) → Three-Address Code / SSA IR** (notice strength reduction replaces expensive `* 2` with cheap left-shift `<< 1`!):
```text
%t1 = shl i64 %b, 1
%x  = add i64 %a, %t1
```

**6. Backend ([[CMP-06]]) → x86-64 machine instructions** (assuming `%a` in `rdi`, `%b` in `rsi`, `%x` in `rax`):
```asm
lea rax, [rdi + rsi*2]   ; instruction selection fuses shift+add into ONE instruction!
```

Every stage turned an impossibly huge problem into a clean, verifiable micro-transformation: the lexer never worried about precedence, the parser never worried about types, the optimiser never worried about x86 `lea`, and the backend never worried about whitespace.

> [!why] Analysis vs synthesis
> Textbooks often group the frontend as **analysis** (breaking source apart to verify rules and recover meaning) and the middle-end + backend as **synthesis** (constructing equivalent, faster target code). Crucially, the compiler must preserve **observable semantics**—including defined side effects, I/O order, and exit codes—across every single transformation.

> [!pause] Pause and check
> Suppose a company has 5 languages and 4 CPU architectures, and wants to add a 6th language and a 5th architecture. How many new components are needed *with* a shared IR versus *without* one?

<details class="answer">
<summary>Answer</summary>

With a shared IR, you write **2** new components (1 frontend + 1 backend, moving from $5+4=9$ to $6+5=11$). Without a shared IR, you would jump from $5 \times 4 = 20$ compilers to $6 \times 5 = 30$—requiring **10** new compiler implementations.
</details>
