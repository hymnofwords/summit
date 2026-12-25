---
id: CMP-01.04
title: "Bootstrapping and the T-diagram"
level: L2
hard: false
prereqs: ["CMP-01.01"]
cues: ["bootstrapping", "self-hosting compiler", "T-diagram", "Tombstone diagram", "cross-compilation", "canadian cross", "trusting trust", "Ken Thompson", "stage0 stage1 stage2"]
---

> [!story] The chicken, the egg, and the first hammer
> How do you build a metal hammer if you need a hammer to forge metal? You start with a stone, hammer a rough copper head, use that to shape a steel die, and then use the steel die to stamp precision hammers forever after. Compilers do the exact same thing: GCC is written in C++, Rust's `rustc` is written in Rust, Go is written in Go, and TypeScript is written in TypeScript.

A **self-hosting compiler** is a compiler for language $L$ written *in* language $L$ itself. Reaching that point from nothing is called **bootstrapping**.

### Tombstone diagrams (T-diagrams)

Compiler engineers reason about compilation chains using **T-diagrams**, where a compiler written in **Implementation language $I$** translating **Source language $S$** to **Target language $T$** is written `S -> T (in I)`:

```text
   +---------+---------+
   |    S    |    T    |
   +----+----+----+----+
        |    I    |
        +---------+
```

Two legal combinations let you snap T-diagrams together:
1. **Run a compiler:** a compiler `S -> T (in I)` can run directly on a machine that executes `I` (or an interpreter for `I`).
2. **Compile a compiler:** feed `S -> T (in I)` as source input into an existing compiler `I -> M (in H)` (running on host `H`) to produce `S -> T (in M)`!

### The classic three-stage bootstrap verification

Suppose you modify `rustc` (version $N$) and want to verify the new compiler faithfully compiles itself:
- **Stage 0:** existing released binary `rustc_{N-1}` compiles source of `rustc_N` → produces **Stage 1** compiler binary.
- **Stage 1:** Stage 1 compiles the *exact same* source of `rustc_N` → produces **Stage 2** binary (now containing all new codegen/optimisations of version $N$!).
- **Stage 2:** Stage 2 compiles the source of `rustc_N` once more → produces **Stage 3**.
- **Reproducibility check:** **Stage 2 and Stage 3 must be byte-for-byte identical!** Any mismatch immediately exposes a miscompilation bug introduced in version $N$.

### Cross-compilation and the Canadian Cross

- **Cross-compilation:** compiling on host `x86-64` to emit code for target `ARM64` (`L -> ARM64 (in x86-64)`).
- **Canadian Cross:** using a *build* machine `A` to compile a compiler that will run on *host* machine `B` and emit code for *target* machine `C` (3 distinct architectures!).

### Ken Thompson's *Trusting Trust* (1984)

In his Turing Award lecture *"Reflections on Trusting Trust"*, Ken Thompson revealed a chilling property of self-hosting compilers:
1. Add a backdoor trigger to a compiler that injects a flaw whenever compiling the `login` program.
2. Add a *second* trigger that injects **both** triggers whenever the compiler detects it is compiling *itself*.
3. Compile the compiler binary once, then **delete both backdoors completely from the source code!**

Now the clean source code compiles cleanly—yet the resulting binary permanently re-infects every future build of both `login` and the compiler itself! No amount of source-code auditing can spot it. Practical defense: **Diverse Double-Compiling (DDC)** (David Wheeler, 2005)—compiling the same source with two independent compilers (e.g. GCC and Clang) and checking they produce equivalent behaviour/output.

> [!pause] Pause and check
> Suppose you have a machine running `x86`, a C compiler `C -> x86 (in x86)`, and you write a brand-new language `Mini` compiler `Mini -> x86 (in C)`. In how many steps do you produce a native compiler for `Mini`?

<details class="answer">
<summary>Answer</summary>

One compilation step: feed `Mini -> x86 (in C)` into the existing `C -> x86 (in x86)` compiler to get `Mini -> x86 (in x86)`. Once you later rewrite the `Mini` compiler *in* `Mini`, you can compile that with your Stage 0 binary to become self-hosting.
</details>
