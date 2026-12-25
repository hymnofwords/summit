---
id: ARC-03.01
title: "Von Neumann architecture and datapath components"
level: L1
hard: false
prereqs: ["ARC-02.04 (forward)"]
cues: ["von Neumann architecture", "Harvard architecture", "modified Harvard", "stored-program computer", "program counter", "instruction register", "MAR", "MDR", "register file", "CPU buses", "endianness", "little-endian", "big-endian"]
---

> [!story] The cook who reads recipes from the same pantry
> Early calculating machines had to be physically rewired—like moving train tracks—to solve a different problem. John von Neumann and his colleagues championed a radical shortcut: write the recipe (the program) onto the same index cards as the ingredients (the data), and keep them in one shared cabinet. Now changing the program is just loading different cards into memory.

A computer built from gates and flip-flops ([[ARC-02]]) becomes a **general-purpose** machine the moment instructions live in memory right alongside data. That **stored-program concept** defines modern computing.

![Five-step CPU instruction cycle showing Fetch (PC to IR), Decode (Control Unit and RegFile), Execute (ALU), Memory (load/store), and Write-Back (rd) with next-PC feedback.](img/overview.svg)

### Von Neumann vs Harvard architecture

| Feature | Von Neumann | Harvard | Modified Harvard (Modern CPUs) |
|---|---|---|---|
| Program & data memory | Single unified memory | Two physically separate memories | Unified main RAM; **split L1I and L1D caches** |
| Fetch + data access in same cycle | No (structural conflict) | Yes (parallel buses) | Yes (when both hit L1) |
| Dynamic code loading / JIT | Natural (code is just bytes) | Harder (code memory often ROM) | Natural (cache coherence/flush needed) |
| Typical examples | Classic desktops, conceptual models | Microcontrollers (AVR, PIC), DSPs | x86-64, ARM Cortex, Apple Silicon, RISC-V |

The shared memory bus in a pure von Neumann machine creates the **von Neumann bottleneck**: the CPU spends much of its time waiting to fetch instructions and data over a single narrow channel rather than computing. Modern chips solve this at the core boundary by using separate L1 instruction and data caches while keeping one unified address space underneath (see [[ARC-06]]).

### Inside the CPU: datapath and control

```text
+-------------------------------------------------------------------+
|                               CPU                                 |
|  +-----------------+      +------------------------------------+  |
|  |  Control Unit   |      |              Datapath              |  |
|  |  - Decoder/FSM  |      |   +------+   +----------------+    |  |
|  |  - Signals      |----->|   |  PC  |   | Register File  |    |  |
|  +-----------------+      |   +------+   |  r0 .. r31     |    |  |
|          ^                |   +------+   +-------+--------+    |  |
|          | opcode/flags   |   |  IR  |           |             |  |
|          +----------------|---+------+   +-------v--------+    |  |
|                           |              |      ALU       |    |  |
|                           |   +-----+    +-------+--------+    |  |
|                           |   | MAR |            |             |  |
|                           |   +--+--+    +-------v--------+    |  |
|                           |      |       |      MDR       |    |  |
|                           +------+-------+-------+--------+----+  |
+----------------------------------|---------------|----------------+
                                   | Address Bus   | Data Bus
                                   v               v  (Control Bus: R/W, CLK, IRQ)
                          +-------------------------------+
                          |        Main Memory (RAM)      |
                          +-------------------------------+
```

Key internal components:

- **Program Counter (`PC`)**: holds the memory address of the **next** instruction to fetch.
- **Instruction Register (`IR`)**: holds the binary encoding of the instruction currently being decoded and executed.
- **Memory Address Register (`MAR`)**: sends the target byte address onto the address bus (for either instruction fetch or data load/store).
- **Memory Data Register (`MDR`)**: buffers the word coming from RAM on a read or heading to RAM on a write.
- **Register File**: a tiny, ultra-fast array of flip-flop-based general-purpose registers (typically 16 to 32 integer registers, each 32 or 64 bits wide). Most designs have **two read ports and one write port** so one instruction can read `rs1` and `rs2` while writing `rd` in the same cycle.
- **ALU**: performs arithmetic, logic, shifts, and comparisons ([[ARC-02.03]]).
- **Status/Flags Register** (on x86/ARM; omitted on RISC-V): holds `N`, `Z`, `C`, `V` condition flags.
- **Control Unit**: reads the opcode bits from `IR` (plus flags) and raises the exact control wires (`RegWrite`, `MemRead`, `MemWrite`, `ALUSrc`, `ALUOp`, `Branch`) that steer multiplexers and write enables.

### The three system buses

1. **Address bus** (unidirectional from CPU to RAM/devices): width determines maximum directly addressable physical bytes. A 32-bit address bus covers $2^{32} = 4\text{ GiB}$; a 48-bit physical/virtual address covers $2^{48} = 256\text{ TiB}$.
2. **Data bus** (bidirectional): carries the actual bytes/words per transfer (often 64 bits wide on a memory channel).
3. **Control bus**: carries coordination signals such as `Read`/`Write` enable, byte-mask enables, `Ready`/`Wait`, `Reset`, and interrupt request (`IRQ`).

### Byte addressing and endianness

Memory is **byte-addressable**: every single byte has its own unique address. When a 32-bit integer `0x12345678` is stored starting at address `0x1000`, which byte goes where?

| Order | `0x1000` | `0x1001` | `0x1002` | `0x1003` | Used by |
|---|:-:|:-:|:-:|:-:|---|
| **Little-endian** | `0x78` (LSB) | `0x56` | `0x34` | `0x12` (MSB) | x86-64, RISC-V, modern ARM |
| **Big-endian** | `0x12` (MSB) | `0x34` | `0x56` | `0x78` (LSB) | Network protocols (IP/TCP), classic PowerPC/SPARC |

Endianness **only** reorders bytes inside a multi-byte scalar; it does **not** reverse the bits inside a byte or the order of characters in a UTF-8/ASCII string!

### Common mistakes

> [!watch] Saying a "64-bit CPU" has a 64-bit physical address bus
> Register width is 64 bits, so pointers hold 64 bits, yet current x86-64 and ARM64 CPUs only wire 48 or 57 virtual bits and ~40–52 physical address bits—plenty for terabytes to petabytes without wasting pins and page-table space.

> [!watch] Believing von Neumann means data and code cannot have permissions
> Modern CPUs still tag memory pages with read/write/execute bits (`R`, `W`, `X`) via the MMU ([[OS-06]]), blocking attackers from executing data buffers as code (`NX` / `W^X`).

> [!watch] Thinking big-endian flips ASCII strings
> The string `"ABCD"` lives at addresses `0x1000..0x1003` as `41 42 43 44` on **both** little-endian and big-endian machines, because each character is 1 byte.

### Check yourself

<details class="answer">
<summary>How many distinct byte addresses can a 36-bit physical address bus address?</summary>

$2^{36} = 2^6 \times 2^{30} = 64\text{ GiB}$.
</details>

<details class="answer">
<summary>On a little-endian machine, if bytes `EF BE AD DE` sit at `0x2000..0x2003`, what 32-bit hex integer do they represent?</summary>

`0xDEADBEEF`. The lowest address (`0x2000`) holds the least significant byte (`EF`), and `0x2003` holds the most significant byte (`DE`).
</details>

<details class="answer">
<summary>Why does a register file typically have two read ports instead of one?</summary>

Binary arithmetic instructions like `add r3, r1, r2` need both source operands simultaneously to feed the ALU's `A` and `B` inputs in a single cycle.
</details>
