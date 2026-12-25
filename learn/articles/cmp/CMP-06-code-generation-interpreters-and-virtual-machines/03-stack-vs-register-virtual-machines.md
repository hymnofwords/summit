---
id: CMP-06.03
title: "Stack vs register virtual machines and dispatch"
level: L3
hard: false
prereqs: ["CMP-01.02"]
cues: ["stack VM", "register VM", "bytecode", "dispatch loop", "switch dispatch", "direct threaded code", "computed goto", "branch prediction", "JVM", "WebAssembly", "Lua VM"]
---

> [!story] Passing notes through a single tray vs labeled pigeonholes
> A **stack VM** gives every instruction a single implicit tray: `ADD` pops the top two numbers off the tray and drops the sum back on top—so instructions are tiny (1 byte each!) because they name no registers. A **register VM** gives every function a row of numbered pigeonholes (`r0`..`r255`): `ADD r3, r1, r2` is wider (4 bytes), yet finishes in **one dispatch** instead of four.

Bytecode VMs power Python, Java, WebAssembly, Lua, Erlang, Ruby, and Android's Dalvik/ART. Two architectural choices dominate their speed: **operand style** and **dispatch loop**.

### Stack VM vs Register VM

Compare compiling `a = b + c` (assuming `a, b, c` are local variables):

```text
Stack VM (4 instructions, ~7 bytes):      Register VM (1 instruction, 4 bytes):
  PUSH_LOCAL  b                           ADD  r_a, r_b, r_c
  PUSH_LOCAL  c
  ADD
  STORE_LOCAL a
```

| Dimension | Stack VM (JVM, CPython, Wasm) | Register VM (Lua 5+, Dalvik/ART, BEAM) |
|---|---|---|
| Bytecode size (overall) | Smaller (implicit operands) | Larger per instruction, fewer total ops |
| Compiler complexity | Trivial (post-order AST walk!) | Harder (needs local register allocator) |
| Bytecode verification | Easy (track stack height/types) | Slightly more complex |
| Interpreter dispatch count | **Higher** (~30–50% more dispatches) | **Lower** (fewer loop iterations & less stack copying) |

*Note:* "registers" inside a register VM are **virtual slots inside the current stack frame array** (not physical CPU registers!). Their win comes mainly from cutting **dispatch count** and avoiding redundant `push`/`pop` memory traffic.

### Dispatch loops: `switch` vs direct threaded code

An interpreter executes a tight Fetch–Decode–Execute loop. How you jump to the next opcode handler dominates performance due to **CPU branch prediction**:

**1. Classic `switch` dispatch:**
```pseudo
loop:
    op = *ip++
    switch op:
        case OP_ADD:  ...; break    // jumps BACK to single shared `switch` jmp!
        case OP_SUB:  ...; break
        case OP_LOAD: ...; break
```
Every opcode handler jumps back to **one single indirect branch** (`jmp [table + op*8]`). Modern CPUs predict indirect jumps using a **Branch Target Buffer (BTB)** keyed by the jump's address—so all opcodes compete for *one* slot, causing massive **branch mispredictions (~50–80%)** and 10–20 cycle pipeline flushes per bytecode!

**2. Direct threaded code (computed goto — GCC/Clang extension):**
```pseudo
// Jump table of label addresses; END of every handler dispatches directly!
DISPATCH(): goto *dispatchTable[*ip++]

op_add:
    // ... perform add ...
    DISPATCH()
op_load:
    // ... perform load ...
    DISPATCH()
```
Now **every opcode handler owns its own indirect jump instruction and BTB entry**! When `LOAD_LOCAL` is frequently followed by `ADD`, the CPU predicts `op_load → op_add` accurately—often delivering **1.5×–2.5× speedup** on the exact same bytecode! (CPython, Ruby YARV, LuaJIT's fallback, and JSC's LLInt all use threaded dispatch.)

> [!why] Superinstructions push further
> Once you profile common bytecode pairs (like `LOAD_CONST` + `RETURN`, or `LOAD_LOCAL` + `LOAD_LOCAL` + `ADD`), fusing them into a single **superinstruction** eliminates both intermediate stack pushes and an entire dispatch jump!

> [!pause] Pause and check
> Why does a register VM generally execute *fewer* bytecode dispatch steps than a stack VM on arithmetic-heavy code?

<details class="answer">
<summary>Answer</summary>

Each register instruction specifies source and destination operand slots inline (3-address form), doing in 1 dispatch what a stack VM needs 3–4 dispatches (`LOAD`, `LOAD`, `ADD`, `STORE`) to shuttle values through the operand stack.
</details>
