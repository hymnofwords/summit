---
id: PL-01.01
title: "Imperative and procedural programming"
level: L1
hard: false
prereqs: []
cues: ["imperative programming", "procedural programming", "structured programming", "von Neumann bottleneck", "Dijkstra goto", "mutable state", "subroutines", "Bohm-Jacopini theorem"]
---

> [!story] The recipe card and the kitchen
> An imperative program reads like a kitchen recipe: "Pre-heat the oven. Take a bowl. Add two eggs. Beat until smooth." Every line modifies the world on the counter. If you read line four out of context, you cannot know what is in the bowl without replaying lines one through three. That mental replay is both the power and the hazard of imperative code.

Imperative programming is the oldest paradigm because it mirrors the hardware it runs on. A classical von Neumann computer consists of a processor, a flat array of addressable memory cells, and a bus connecting them. Programs execute one instruction at a time, reading values from memory, transforming them in registers, and writing results back to memory.

![Four programming paradigm axes comparing Imperative, OOP, Functional, and Logic/Declarative by state and control flow](img/overview.svg)

### The von Neumann model and mutable state

In imperative code, a **variable** is not a mathematical unknown—it is a named box in memory whose contents change over time. Assignment (`x = x + 1`) is a command to overwrite a box, not a statement of equality. This single idea makes computation close to machine instructions, which is why imperative languages achieve predictable performance and tight control over memory layout.

The cost is the **von Neumann bottleneck** (a term John Backus popularised in his 1977 Turing Award lecture): programs spend huge effort ferrying individual words back and forth across the CPU–memory bus, and reasoning about code requires tracking *time*. If two pointers refer to the same box—**aliasing**—then modifying one silently alters what the other sees.

```pseudo
// Imperative: meaning depends on execution order and shared state
total = 0
i = 0
while i < length(items):
    total = total + items[i]
    i = i + 1
```

Swapping the order of two lines in an imperative program frequently breaks correctness because statements communicate through side effects on shared state.

### Structured programming and the elimination of `goto`

Early machine code and assembly relied on unconditional jumps (`goto`) to build loops and conditionals. As programs grew, control flow became a tangled graph ("spaghetti code"). You could not read a block from top to bottom and state what must be true on entry and exit.

In 1966, Corrado Böhm and Giuseppe Jacopini proved the **structured program theorem**: any single-entry, single-exit flowchart can be built using just three control structures:

1. **Sequence** — do `A`, then do `B`.
2. **Selection** — `if cond then A else B`.
3. **Iteration** — `while cond do A`.

In 1968, Edsger Dijkstra argued in his famous letter that unrestricted `goto` destroys the direct correspondence between the static text of a program and the dynamic progress of execution. With structured blocks, a reader can point to any line and describe the program's progress using a nested coordinate: "inside loop iteration `i`, in the `else` branch." That nesting lets you attach **loop invariants** and prove correctness locally instead of tracing every jump in the file.

### Procedural decomposition

Structured control flow keeps small functions readable; **procedural programming** scales the idea up by packaging sequences of steps into named **procedures** (or subroutines) with explicit parameters and local variables.

> [!why] Why procedures beat copy-pasting blocks
> A well-designed procedure turns a multi-step mechanism into a single conceptual verb. Its signature acts as a contract: callers supply inputs and rely on the postcondition, without reading the body. Equally important, local variables live only while the procedure runs (see [[PL-03]] and [[PL-04]]), which stops unrelated parts of a program from trampling each other's temporary counters.

Good procedural design obeys two classic heuristics:

| Heuristic | Meaning | Failure symptom |
|---|---|---|
| High cohesion | Statements inside a procedure serve one clear job | Function named `processAndLogAndEmail` |
| Low coupling | Procedures share data via explicit arguments, not globals | Changing a global flag breaks a distant module |

Procedural programming still carries a fundamental risk: if procedures communicate through large mutable global structures or pass mutable arrays around without clear ownership, hidden temporal coupling creeps back in. That tension directly motivates both object-oriented encapsulation ([[PL-01.03]], [[PL-06]]) and pure functional programming ([[PL-01.03]], [[PL-05]]).

> [!pause] Pause and check
> Suppose procedure `f(a, b)` modifies `a[0] = 99` and returns `b[0]`. Call `f(x, x)` where `x = [1, 2]`. What does it return, and why would a compiler or human reader be surprised?

<details class="answer">
<summary>Answer</summary>

It returns `99`, not `1`. Because `a` and `b` alias the same underlying array `x`, mutating through `a` silently changes what `b` observes.
</details>
