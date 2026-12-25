---
id: CMP-01.02
title: "Compilers, interpreters and JITs"
level: L1
hard: false
prereqs: ["CMP-01.01"]
cues: ["compiler vs interpreter", "tree-walk interpreter", "bytecode VM", "AOT compilation", "JIT compilation", "tracing JIT", "method JIT", "warm-up time", "deoptimization"]
---

> [!story] Translating a novel vs live simultaneous interpretation
> Translating a book into another language before printing (**AOT compilation**) takes work up front, yet once printed, millions of readers blaze through it effortlessly. A live translator reading sentence by sentence (**interpretation**) starts immediately with zero prep time, at the cost of repeating the translation work on every single sentence—even inside a loop that runs a million times. A **JIT** listens live, notices which chapters everyone keeps re-reading, and hurriedly translates *those* chapters into printed pages while the talk continues.

"Compiled language" vs "interpreted language" is a property of an **implementation**, not a language itself! Python has CPython (bytecode VM), PyPy (tracing JIT), and Cython/Nuitka (AOT); JavaScript has V8/SpiderMonkey (multi-tier JITs); C even has interpreters (Cling).

### The four execution models

1. **Tree-walk interpreter** (early Ruby, simple DSLs): parses source into an AST and recursively evaluates each node directly. Easiest to build and debug, yet slow (~50–200× slower than C) because every loop iteration chases heap pointers and branches on AST node tags.
2. **Bytecode virtual machine** (CPython, Lua, Ruby YARV, early JVM): compiles the AST into a compact flat array of stack- or register-based opcodes (see [[CMP-06.03]]). Fetching sequential bytes improves cache locality dramatically, delivering ~5–20× speedup over tree-walking while staying fully portable.
3. **Ahead-of-time (AOT) native compiler** (C, C++, Rust, Go, Swift, Haskell GHC): compiles all the way to target CPU machine code before distribution. Instant startup, zero compiler shipped at runtime, peak predictable throughput—at the cost of longer build times and shipping per-OS/per-CPU binaries.
4. **Just-in-time (JIT) compiler** (HotSpot JVM, V8, .NET CLR, PyPy, LuaJIT): starts executing quickly in an interpreter or baseline compiler, **profiles** hot functions/loops and observed runtime types, and dynamically emits specialised native machine code for the hot paths!

### Method JIT vs tracing JIT

- **Method JIT** (V8, HotSpot, .NET): compiles an entire hot *function* at a time when its invocation counter crosses a threshold.
- **Tracing JIT** (LuaJIT, PyPy): records the linear sequence of bytecodes executed along a *hot loop path* (automatically flattening/inlining every call inside the loop!) and compiles that single hot trace.

> [!why] How a JIT can sometimes beat AOT C++
> An AOT compiler must emit safe code for *every possible* CPU generation and every branch of dynamic polymorphism. A JIT observes the exact running machine (emitting AVX-512 if present), knows the exact concrete classes flowing through a hot call site (speculatively inlining them!), and folds runtime configuration flags as constants. If an assumption ever breaks at runtime, **deoptimization** safely drops back to the interpreter frame and continues!

### Choosing on the real trade-off curve

| Workload | Best execution model | Why |
|---|---|---|
| Short-lived CLI tool (<100 ms runtime) | AOT | Zero JIT warm-up latency |
| Long-running web service / database | AOT or tiered JIT | Both amortise compile time; peak throughput wins |
| Sandboxed plugin / config / browser | Bytecode VM or tiered JIT | Portable binary, safe sandbox, fast startup |
| Teaching language / tiny DSL | Tree-walk or bytecode VM | Minimum code to write and maintain |

> [!pause] Pause and check
> Why do modern JavaScript engines like V8 execute a script through an interpreter first instead of running the full optimising compiler immediately on load?

<details class="answer">
<summary>Answer</summary>

Most loaded code runs only once (startup/setup) and never executes inside a hot loop. Compiling everything with an expensive optimiser would stall page load and waste memory without benefiting performance; interpreting first yields fast startup *and* gathers type/frequency profiles so the optimiser focuses solely on hot code.
</details>
