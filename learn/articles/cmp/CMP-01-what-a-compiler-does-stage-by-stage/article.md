## The 60-second version

A compiler is a sequence of small, clean translations that turn flat source characters into fast executable instructions while preserving meaning.

- **Three-part pipeline:** the **frontend** checks syntax and meaning (lexing → parsing → semantic/type checking), the **middle-end** optimises a language- and CPU-neutral **IR** (turning $M \times N$ compilers into $M + N$), and the **backend** lowers IR to machine code (instruction selection, register allocation, scheduling) ([[CMP-01.01]]).
- **Execution spectrum:** **tree-walk interpreters** are simplest, **bytecode VMs** trade complexity for ~10× speedup, **AOT compilers** give peak startup/throughput, and **JIT compilers** combine fast startup with profile-guided specialisation ([[CMP-01.02]]).
- **Great diagnostics** attach byte-offset **source spans** to every token and AST node, recover cleanly after syntax errors, and suppress cascading noise ([[CMP-01.03]]).
- **Bootstrapping** builds a self-hosting compiler using staged builds (visualised with **T-diagrams**), carrying a subtle security lesson from Ken Thompson's *Trusting Trust* ([[CMP-01.04]]).

## Use this when

**You are building a DSL, config validator, or toy language.** Pick the smallest slice you need—often lexer + recursive-descent parser + direct evaluator is under 500 lines ([[CMP-01.01]], [[CMP-01.02]]).

**One typo produces 40 confusing error messages.** Improve error recovery (synchronisation tokens + poison/error types) rather than aborting or guessing wildly ([[CMP-01.03]]).

**You are debating AOT vs bytecode VM vs JIT for a new runtime.** Weigh startup latency, deployment portability, peak throughput, and dynamic features ([[CMP-01.02]]).

**You wonder how the very first C or Rust compiler was compiled.** Trace the bootstrap chain using T-diagrams ([[CMP-01.04]]).

**Not this topic:** each deep stage has its own article: lexing ([[CMP-02]]), parsing ([[CMP-03]]), semantics/types ([[CMP-04]]), IR/optimisation ([[CMP-05]]), and codegen/VMs/JITs ([[CMP-06]]).

### Where should the error appear?

Compare a missing closing parenthesis with a reference to an undeclared variable. Both can stop compilation. Which one can a compiler spot just by looking at the shape of the expression?

The parser knows that an opening parenthesis needs a partner. A variable name can fit the grammar perfectly, so checking it requires a later look at the names in scope. Separating the stages helps you read a diagnostic. Fixing the first syntax error may also clear several later messages caused by the same missing symbol.

## When you're stuck on a problem like this

1. **Inspect the output of each phase.** Print tokens, AST, typed AST, and IR separately—never debug a lexer bug by staring at wrong assembly ([[CMP-01.01]]).
2. **Separate language rules from target CPU quirks.** Never bake x86 register names into your type checker; keep a clean IR boundary ([[CMP-01.01]]).
3. **Preserve spans from byte zero.** Retrofitting line/column tracking onto an AST later is painful; carry `(file_id, start, end)` offsets everywhere ([[CMP-01.03]]).
4. **Prevent error cascades with sentinel `ErrorType` / `Poison` nodes.** Once an expression fails type checking, return `ErrorType` which silently unifies with everything downstream ([[CMP-01.03]]).

### Three small cases

**Adding a new CPU architecture (RISC-V) to a compiler supporting 8 languages.** With a shared IR like LLVM IR, you write **1** new backend instead of **8** separate compilers ([[CMP-01.01]]).

**A CLI tool written in Java/JS feels sluggish compared to Go/Rust.** Short-lived commands exit before the JIT finishes warming up; AOT compilation eliminates warm-up cost ([[CMP-01.02]]).

**A compiler prints `expected ';' on line 10` when the missing semicolon was at the end of line 9.** Tokens carry their own start span; good diagnostics track the *previous* token's end span for missing delimiters ([[CMP-01.03]]).

## Cheat card

```text
Source text -> Lexer -> Tokens -> Parser -> AST -> Semantic/Type Check -> Typed AST
   -> Lowering -> IR (SSA/CFG) -> Optimiser -> Optimised IR
   -> Instruction Selection -> Register Allocation -> Machine Code / Bytecode
```

| Execution model | Startup speed | Peak throughput | Portability | Implementation effort |
|---|---|---|---|---|
| Tree-walk interpreter | Instant | Slowest (~1×) | High | Very low |
| Bytecode VM | Fast | Moderate (~5–20×) | High | Low–Medium |
| JIT (tiered) | Good | Very high (~50–200×) | High | Very high |
| AOT native compiler | Instant | Very high (~100–250×) | Per-target binary | High |

**The one sentence.** A compiler works because every hard leap—characters to meaning to fast machine instructions—is broken into small representations where each invariant is easy to check and transform.
