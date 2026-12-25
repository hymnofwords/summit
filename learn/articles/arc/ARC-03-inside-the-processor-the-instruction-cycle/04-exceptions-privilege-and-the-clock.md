---
id: ARC-03.04
title: "Exceptions, privilege levels and the power wall"
level: L3
hard: false
prereqs: ["ARC-03.03"]
cues: ["power wall", "dynamic power", "Dennard scaling", "exceptions vs interrupts", "trap", "syscall", "vector table", "privilege mode", "ring 0 ring 3", "precise exception"]
---

> [!story] The speedometer hits a heat limit
> Between 1985 and 2004, desktop CPU clocks rocketed from 10 MHz to nearly 4 GHz—a 400× jump—because shrinking transistors let engineers lower voltage and boost speed without overheating the chip. Around 2005, voltage hit a physics floor (~0.7–1.0 V) where transistors start leaking current even when turned off. Pushing frequency higher simply melted the silicon, ending the free lunch of single-core clock speedups.

Two physical and architectural guardrails complete our picture of a processor core: **energy limits** (why clocks plateaued) and **hardware protection/exceptions** (how the CPU safely cooperates with an operating system).

### The power wall and end of Dennard scaling

CMOS dynamic power—the energy burned switching transistors from `0` to `1` and back—follows:
$$P_{\text{dyn}} = \alpha \cdot C \cdot V^2 \cdot f$$

- $\alpha$: activity factor (fraction of transistors switching per cycle)
- $C$: total load capacitance (grows with transistor count)
- $V$: supply voltage (note the **squared** term!)
- $f$: clock frequency

For decades, **Dennard scaling** shrunk $C$ and $V$ together, keeping power density constant as $f$ climbed. Once $V$ hit its minimum threshold (lowering it further slows switching drastically or lets thermal noise flip bits), keeping power within a chip's cooling budget (~15–250 W) meant **$f$ could no longer keep rising**—pushing the industry toward **more cores** ([[ARC-08]]), wider SIMD, and domain-specific accelerators (GPUs, TPUs).

Meanwhile, **static (leakage) power** ($P_{\text{static}} = I_{\text{leak}} \cdot V$) now accounts for a large fraction of chip power because ultra-thin transistor gates leak electrons even when "off".

#### Worked calculation: why voltage scaling matters so much

Suppose a laptop core runs at $V = 1.0\text{ V}$, $f = 4.0\text{ GHz}$, drawing $40\text{ W}$ of dynamic power. Dropping frequency by 25% to `3.0 GHz` **at the same voltage** lowers power to $30\text{ W}$ (25% savings). If lowering frequency lets you drop voltage by 20% to $0.8\text{ V}$ as well:
$$P_{\text{new}} = 40 \times (0.8)^2 \times \frac{3.0}{4.0} = 40 \times 0.64 \times 0.75 = 19.2\text{ W}$$
More than **half the power disappears** for only a 25% clock cut! That is how **DVFS** (Dynamic Voltage and Frequency Scaling) keeps phones cool and laptops lasting all day.

### Privilege modes: the hardware gatekeeper

An operating system ([[OS-01]]) cannot enforce isolation in software alone; the CPU itself maintains a **privilege level** register bit (or ring):

| Architecture | User mode (unprivileged) | Kernel / Supervisor mode | Hypervisor / Firmware |
|---|---|---|---|
| x86-64 | Ring 3 | Ring 0 | VMX root / Ring -1, SMM |
| ARMv8 (AArch64) | EL0 | EL1 | EL2 (hypervisor), EL3 (secure monitor) |
| RISC-V | U-mode | S-mode | H-extension, M-mode (machine) |

In user mode, attempting a privileged instruction (changing page tables, disabling interrupts, touching hardware I/O ports, halting the CPU) **traps** into the kernel instead of executing.

### Exceptions, traps, and interrupts

When something abnormal or external demands kernel attention, the normal fetch loop is hijacked:

| Event | Synchronous or Asynchronous? | Cause | Typical resume PC |
|---|---|---|---|
| **Fault** | Synchronous | Page fault, divide-by-zero, illegal opcode, protection violation | **Re-run** the faulting instruction (if recoverable) |
| **Trap** | Synchronous | Explicit `syscall` / `ecall` / `svc`, breakpoint (`int 3`) | **Next** instruction (`PC + len`) |
| **Abort** | Synchronous | Severe hardware error (double fault, uncorrectable ECC) | Process or system terminates |
| **Interrupt (IRQ)** | Asynchronous | Timer tick, keyboard, network packet, disk completion | **Next** instruction of interrupted stream |

Step-by-step hardware handling when an exception fires:

1. Finish committing all instructions *older* than the faulting instruction; cancel any younger ones (a **precise exception**).
2. Save the faulting/return `PC` into a special register (e.g., `sepc` on RISC-V, `ELR_EL1` on ARM, or pushed to kernel stack on x86-64) and record the **cause code** (`scause`, `ESR_EL1`, vector number).
3. Switch privilege mode to kernel/supervisor and typically disable further maskable interrupts so the handler can save state safely.
4. Load `PC` from the **interrupt/exception vector table** (base register like `stvec`, `VBAR_EL1`, or `IDTR`).
5. The kernel saves general-purpose registers, runs the handler, restores registers, and executes a privileged return (`sret`, `eret`, `iretq`) that simultaneously drops back to user mode and restores `PC`.

### Common mistakes

> [!watch] Saying a clock speed increase increases power linearly
> If voltage stays fixed, power is linear in $f$. Pushing $f$ past a chip's normal curve requires **raising $V$**, causing power to rise roughly as $f^3$!

> [!watch] Confusing `syscall` with a regular function call
> A function call (`call`) stays in user mode and jumps to a library function. A system call (`syscall`/`ecall`) crosses a hardware privilege boundary into the kernel via a trap vector.

> [!watch] Ignoring precise exceptions
> Without precise exceptions, a page fault in a recoverable program couldn't be resumed cleanly—modern virtual memory ([[OS-07]]) literally depends on them.

### Check yourself

<details class="answer">
<summary>If a chip raises voltage from 1.0 V to 1.2 V and frequency from 3.0 GHz to 3.6 GHz, by what factor does dynamic power increase?</summary>

$(1.2 / 1.0)^2 \times (3.6 / 3.0) = 1.44 \times 1.20 = 1.728\times$ — a **72.8% power surge** for only a 20% clock gain!
</details>

<details class="answer">
<summary>After the OS loads a missing page during a page fault, should it resume at the faulting instruction or the next instruction?</summary>

At the **faulting instruction** itself, so the CPU retries the memory access that now hits the newly loaded page.
</details>

<details class="answer">
<summary>Why does hardware automatically disable interrupts on entry to a trap handler?</summary>

Otherwise a second interrupt arriving immediately could overwrite the saved `sepc`/`scause` registers before software has copied them onto a safe kernel stack.
</details>
