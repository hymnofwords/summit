## The 60-second version

The backend transforms optimised target-independent IR into fast executable code—either native CPU machine instructions or compact bytecode interpreted (and optionally JIT-compiled) by a virtual machine.

- **Instruction selection** covers expression trees/DAGs with target-instruction **tiles** (maximal munch or dynamic programming / BURG), followed by **peephole optimisation** and **instruction scheduling** to avoid CPU pipeline stalls ([[CMP-06.01]]).
- **Register allocation** maps unbounded virtual registers to $k$ physical CPU registers: **Chaitin–Briggs graph coloring** ($k$-coloring the **interference graph** with spilling) dominates AOT compilers; **linear scan** runs in near-linear time for fast JITs ([[CMP-06.02]]).
- **Stack VMs** (JVM, Python, WebAssembly) have compact bytecodes and easy validation; **register VMs** (Lua, Dalvik/ART) emit fewer dispatch instructions. **Direct threaded dispatch** (computed goto) beats a central `switch` by giving every opcode its own branch-predictor slot ([[CMP-06.03]]).
- **Tiered JITs** pair fast startup (interpreter/baseline) with profile-guided optimising compilers, jumping straight into compiled loops mid-execution via **OSR** and safely bailing out on failed type assumptions via **deoptimization** ([[CMP-06.04]]).

## Use this when

**A tight function suddenly runs 5× slower after adding one extra local variable.** Register pressure pushed a hot loop variable into a **stack spill** ([[CMP-06.02]]).

**You are designing a bytecode VM for a scripting language or plugin sandbox.** Weigh stack VM simplicity/compactness against register VM dispatch count, and consider computed-goto dispatch ([[CMP-06.03]]).

**A JIT spends more time compiling cold code than running it.** Switch to tiered compilation with invocation counters and linear-scan register allocation in the fast tier ([[CMP-06.02]], [[CMP-06.04]]).

**You see a long sequence like `mov rax, rbx; mov rbx, rax` or `add rax, 0` in emitted assembly.** A tiny sliding-window **peephole optimiser** deletes those instantly ([[CMP-06.01]]).

**Not this topic:** machine-independent SSA and loop optimisations are in [[CMP-05]]; stack-frame calling conventions (ABI) are in [[PL-04.01]].

### A tiny machine with a stack

Give a virtual machine four instructions. Push 8, push 3, subtract, then print. The top item comes off first. Should the machine print 5 or negative 5?

For the usual stack convention the first item popped is the right operand. The machine saves 3, pops 8 and computes 8 minus 3. An interpreter can follow those instructions one by one. A compiler could place the values in registers instead. Both must preserve the order, which addition alone would never test.

## When you're stuck on a problem like this

1. **Remember the interference rule.** Two variables interfere if one is **live** at the *definition* of the other—never overlap two simultaneously live values in the same register ([[CMP-06.02]]).
2. **Spill cold variables, not inner-loop counters.** Weight spill cost by $10^{\text{loopDepth}}$ ([[CMP-06.02]]).
3. **In a VM, dispatch overhead often dominates instruction work.** Replacing one giant `switch` with direct threaded code removes the shared indirect branch bottleneck ([[CMP-06.03]]).
4. **In a JIT, separate *deopt safety* from *speculative speed*.** Every speculative assumption (`isInt`, `shape == S2`) needs a guard + side-table mapping back to the exact interpreter PC and local slots ([[CMP-06.04]]).

### Three small cases

**x86-64 emits `lea rax, [rdi + rsi*4 + 8]` for `arr[i].field`.** Tree tiling matched a single 4-node address calculation pattern into one complex `lea` tile ([[CMP-06.01]]).

**A naive `switch`-based interpreter gets ~50% branch mispredictions on dispatch.** The CPU branch target buffer sees only *one* indirect jump inside the `switch` header; duplicating the dispatch jump at the end of each opcode handler (**threaded code**) predicts opcode *bigrams* (like `LOAD_LOCAL → ADD`) accurately ([[CMP-06.03]]).

**A function with a 1-billion-iteration loop is called only once, yet still gets JIT-compiled.** **On-Stack Replacement (OSR)** compiles the hot loop from its back-edge counter and transfers the live interpreter frame into the compiled loop body mid-run ([[CMP-06.04]]).

## Cheat card

| Register allocator | Algorithm | Quality | Compile speed | Typical user |
|---|---|---|---|---|
| **Chaitin–Briggs** | $k$-coloring interference graph | Excellent | Slower ($O(V^2)$–$O(VE)$) | GCC, Clang/LLVM, HotSpot C2 |
| **Linear scan** | Greedy sweep over sorted live intervals | Good (~5–10% slower) | Very fast ($O(n \log n)$) | JITs (V8 baseline, Go/JVM C1) |

| VM architecture | Bytecode density | Dispatches per expr `a = b + c` | Target examples |
|---|---|---|---|
| **Stack VM** | Very compact (0-addr ops) | 4 (`PUSH b; PUSH c; ADD; POP a`) | JVM, CPython, Wasm |
| **Register VM** | Slightly larger (3-addr ops) | 1 (`ADD rA, rB, rC`) | Lua 5+, Dalvik/ART |

**The one sentence.** A backend wins performance by covering IR with dense hardware tiles, keeping hot values in physical registers, and dispatching or JIT-specialising only the paths that truly run.
