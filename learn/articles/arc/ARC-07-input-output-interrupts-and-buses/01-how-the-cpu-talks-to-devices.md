---
id: ARC-07.01
title: "How the CPU talks to devices: controllers and MMIO"
level: L2
hard: false
prereqs: ["ARC-03.04 (forward)"]
cues: ["device controller", "MMIO", "memory-mapped IO", "port-mapped IO", "PIO", "status command data register", "uncacheable memory", "memory barrier", "volatile MMIO"]
---

> [!story] The mail slot in the office wall
> The CPU does not reach out and spin a disk platter or push pixels onto an LCD itself. Every peripheral sits behind a **device controller**—a tiny dedicated computer of its own. The CPU simply drops instructions and reads replies through a row of numbered mailboxes (device registers) mounted into the wall.

External devices (keyboards, NVMe SSDs, Wi-Fi chips, GPUs, timers) are orders of magnitude slower than a processor and speak wildly different electrical protocols. A **device controller** abstracts the analog/mechanical device behind a clean set of hardware **registers**:

- **Status register**: read-only flags (`READY`, `BUSY`, `ERROR`, `DATA_AVAILABLE`).
- **Command/Control register**: write actions (`START_READ`, `ENABLE_IRQ`, `RESET`).
- **Data/Buffer registers**: hold small payloads or **DMA buffer pointers** in RAM.

![I/O architecture showing the CPU, Interrupt Controller, and Main Memory connected via the system bus to a DMA controller, device controller, and peripheral.](img/overview.svg)

### Port-mapped I/O vs Memory-mapped I/O

How do CPU instructions address those controller registers?

| Feature | Port-Mapped I/O (PIO) | Memory-Mapped I/O (MMIO) |
|---|---|---|
| Address space | Separate small I/O space (65,536 ports on x86) | Carved straight out of the **physical memory address space** |
| CPU instructions | Special privileged `in` / `out` instructions | **Ordinary** `load` / `store` instructions |
| Protection | Special I/O privilege level (`IOPL`/bitmap) | Reuses standard **virtual memory page tables** ([[OS-06]])! |
| Compiler / addressing | Awkward; fixed register forms | Supports full addressing modes, pointers, structs |
| Used by | Legacy x86 (PS/2, PIT, CMOS, older PCI) | **Modern standard on x86-64, ARM, RISC-V, PCIe** |

Notice how elegant **MMIO** is: the OS simply maps a device's physical register range into the kernel's virtual address space—never into untrusted user processes (unless explicitly granted for user-space drivers or GPUs). A memory write to `0xFED0_0040` never touches DRAM; the memory controller/interconnect routes it straight across PCIe to the device!

### Why MMIO requires special memory rules

Normal RAM is idempotent and side-effect-free: reading address `X` twice returns the same number, caching it in L1 is harmless, and speculative prefetching is safe. **MMIO breaks every single one of those assumptions**:

1. **Reads have side effects**: reading a UART receive-data register *pops* the next character from a FIFO queue! Reading it speculatively or twice loses data.
2. **Writes trigger actions**: writing `1` to a doorbell register launches a DMA transfer; merging two writes into one skips a command!
3. **Device state changes asynchronously**: if the CPU caches a `status` register in L1, a busy-wait loop reads the stale cached `0` forever.

Therefore, OS page tables mark MMIO regions as **Uncacheable (`UC`)** (or **Device-nGnRnE** on ARM: non-Gathering, non-Reordering, no Early write acknowledgement), and drivers use:
- **`volatile` / atomic I/O helpers** (e.g., Linux `readl()` / `writel()`) so compilers never cache or delete accesses.
- **Memory barriers / fences** (e.g., `dsb`, `sfence`, `wmb()`) so all writes to a RAM DMA buffer complete *before* ringing the device's MMIO doorbell!

### Common mistakes

> [!watch] Writing `*(int*)mmio_addr = 1;` without `volatile` or barriers
> An optimising compiler may hoist the read out of a polling loop (`if (ready == 0) while(1);`) or reorder the doorbell write ahead of filling the command buffer!

> [!watch] Thinking MMIO "wastes" physical RAM
> On a 32-bit system with 4 GiB RAM, PCI MMIO windows historically hid ~0.5 GiB of RAM (**the 32-bit PCI hole**). On 64-bit systems with petabytes of address space, mapping MMIO regions costs **zero** real DRAM.

### Check yourself

<details class="answer">
<summary>Why is it essential to mark MMIO pages as non-cacheable and non-speculative in the page table?</summary>

Caching returns stale device status instead of polling hardware, and speculative/redundant reads can accidentally clear interrupt flags or pop bytes from hardware FIFOs.
</details>

<details class="answer">
<summary>How does an OS stop a rogue user program from writing directly to the disk controller's MMIO registers?</summary>

By simply **not mapping** those physical MMIO addresses into the user process's page table (or marking them supervisor-only). Any user attempt triggers a page fault trap!
</details>
