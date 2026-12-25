---
id: ARC-07.02
title: "Polling, interrupts and DMA"
level: L3
hard: false
prereqs: ["ARC-07.01"]
cues: ["polling", "busy waiting", "interrupts", "IRQ", "ISR", "top half bottom half", "interrupt coalescing", "APIC", "DMA", "direct memory access", "ring buffer", "NAPI"]
---

> [!story] Checking the oven vs setting a timer vs hiring a mover
> **Polling** is staring through the oven door every 10 seconds asking "done yet?"—zero lag, yet you get nothing else done. **Interrupts** are setting a kitchen timer so you can chop vegetables until the bell rings. **DMA** is hiring a moving crew: you hand them an inventory sheet (source, destination, length), go work on something completely different, and they ring the doorbell once when the whole house is loaded.

Moving data between a device and RAM involves two separate choices: **how the CPU notices completion** (polling vs interrupts), and **who copies the bytes** (CPU programmed I/O vs DMA).

### Polling vs Interrupt-driven I/O

| Aspect | Polling (spin-wait / scheduled) | Interrupt-driven (IRQ) |
|---|---|---|
| How it works | CPU loops reading `status` until `READY` | Device asserts `IRQ` wire; CPU traps to **ISR** |
| CPU when device is slow/idle | **Wasted** (100% busy-waiting) | **Free** to run other processes or sleep |
| Latency on fast device | **Lowest** (no trap/context-switch overhead) | Higher (~1–5 µs trap, cache pollution) |
| Storm risk at high rates | Immune (bounded by poll loop) | **Livelock!** (CPU spends 100% time inside ISRs) |
| Best for | Ultra-low-latency NVMe (`io_uring` polling), 100 GbE (DPDK), tiny microcontroller loops | Keyboards, mice, SATA/HDD disks, moderate network traffic |

#### Interrupt lifecycle & top-half / bottom-half splitting

When an interrupt arrives (routed via an **APIC / GIC** interrupt controller supporting priorities, masking, and routing to specific CPU cores):

1. CPU finishes current instruction, saves state, enters kernel mode, and jumps via the **IDT/vector table** to the **Interrupt Service Routine (ISR)**.
2. **Top half (hard IRQ)**: runs with local interrupts masked—does the *minimum* urgent work (read hardware status, acknowledge/clear the IRQ line, enqueue work) in microseconds!
3. **Bottom half (deferred work — softirq / tasklet / threaded IRQ)**: runs with interrupts **re-enabled** to do slower processing (parsing TCP packets, waking blocked threads, copying data).
4. CPU returns (`iretq`/`eret`) to whatever process it interrupted.

#### Hybrid approach: interrupt coalescing & Linux NAPI

At 10 Gbps or 100 Gbps networking, packets arrive every few dozen nanoseconds. Taking one interrupt per packet crashes throughput (**interrupt storm**). Real drivers combine **both** strategies:
- **Idle** $\to$ wait for an interrupt (zero wasted CPU).
- **Packet arrives** $\to$ ISR **masks further device interrupts** and switches to **polling** up to a budget (e.g., 64 packets per batch).
- **Queue drains** $\to$ re-enable interrupts and sleep again!

### Direct Memory Access (DMA)

Without DMA, copying a 1 MiB disk read forces the CPU to execute hundreds of thousands of `load`/`store` instructions just to shuttle bytes from controller to RAM (**Programmed I/O**)—trashing L1/L2 caches and stealing CPU time.

With **DMA**, a dedicated DMA engine acts as a bus master alongside the CPU:

```text
  1. CPU writes descriptor {src=disk LBA 500, dst=RAM 0x40000, len=64 KiB}
     into a shared Ring Buffer, then rings MMIO Doorbell.
  2. CPU immediately goes back to running user programs!
  3. [DMA Engine / Device] <=== bulk 64 KiB transfer ===> [ Main RAM 0x40000 ]
  4. Device writes completion entry into Completion Ring & fires ONE IRQ.
  5. CPU ISR wakes waiting process.
```

Modern NVMe SSDs and high-speed NICs use **paired lockless Submission & Completion Ring Buffers** in RAM (`SQ`/`CQ`), eliminating lock contention across cores—each CPU core can even have its own private queue pair!

#### Subtlety: DMA and CPU cache coherence

On **x86-64**, PCIe DMA is usually **cache-coherent** (hardware snoops CPU caches automatically). On many **ARM/RISC-V embedded SoCs**, DMA is **non-coherent**: the OS driver must explicitly **clean (flush) dirty cache lines** to RAM *before* outbound DMA (device reads), and **invalidate** stale cache lines *after* inbound DMA (device writes)!

#### Worked comparison: CPU overhead on a 100 MB/s disk read

- **Programmed I/O** (CPU copies 4 bytes per 50-cycle MMIO read/write): $25\text{M}$ ops $\times 50\text{ cyc} = 1.25\text{B cycles/s}$ (~40% of a 3 GHz core burned purely copying bytes!).
- **DMA** (64 KiB chunks $\to$ 1,562 transfers/s, ~1,000 cycles per setup + IRQ): $1.56\text{M cycles/s}$ (**0.05%** of the core!).

### Common mistakes

> [!watch] Sleeping or taking a blocking mutex inside a hard ISR
> A hard interrupt handler borrows the stack/context of whatever random process was running; if it blocks waiting for a lock or disk I/O, it deadlocks the entire CPU core!

> [!watch] Forgetting non-coherent DMA cache flushes on embedded ARM
> The device writes new data straight into DRAM, yet the CPU happily reads old zeroes left in its L1 cache—a notoriously frustrating driver bug.

### Check yourself

<details class="answer">
<summary>If an ISR executes in 2 µs and a device raises 600,000 interrupts per second, what happens?</summary>

$600{,}000 \times 2\,\mu\text{s} = 1.2\text{ s}$ of ISR work **every second**! The core saturates completely (**receive livelock**) doing zero useful application work. Fix with interrupt coalescing / NAPI batch polling.
</details>

<details class="answer">
<summary>Why do modern NVMe drives expose up to 64,000 submission/completion queue pairs instead of one single command register?</summary>

So every CPU core submits and reaps I/O requests concurrently without acquiring a global lock or bouncing one shared doorbell cache line across cores.
</details>
