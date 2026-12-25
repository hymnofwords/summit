## The 60-second version

A processor talking only to RAM cannot show a pixel, save a file, or receive a packet. **I/O subsystems** connect CPUs to slow, asynchronous external devices without wasting billions of cycles waiting.

- **Register interfaces**: every device controller exposes status, command, and data registers accessed via **Memory-Mapped I/O (MMIO)** (normal loads/stores to uncacheable addresses) or **Port-Mapped I/O** (`in`/`out` on x86) ([[ARC-07.01]]).
- **Three transfer styles**: **polling** (CPU busy-waits—great for ultra-fast NVMe/100G NICs), **interrupts** (device rings a doorbell when ready—great for keyboards/slow I/O), and **DMA** (controller moves bulk buffers directly to/from RAM and sends one interrupt when finished) ([[ARC-07.02]]).
- **Modern interconnects** replaced shared parallel buses with switched serial **point-to-point** links like **PCIe**, delivering huge bandwidth per lane and scaling linearly with lane count (`x1`, `x4`, `x8`, `x16`) ([[ARC-07.03]]).
- **Device drivers & storage**: drivers hide hardware quirks behind OS abstractions; **HDDs** pay millisecond seek/rotation penalties, while **SSDs** eliminate moving parts yet need a **Flash Translation Layer (FTL)** for erase-before-write blocks, wear leveling, and garbage collection ([[ARC-07.04]]).

## Use this when

**You are choosing between polling and interrupts for a network card or NVMe drive.** Interrupt overhead dominates at millions of ops/sec; busy-polling or hybrid interrupt coalescing wins at ultra-high throughput ([[ARC-07.02]]).

**You wonder why writing a device register in code got "optimised away" or reordered.** MMIO regions must be marked **uncacheable** and **strongly ordered** (plus `volatile` / memory barriers) ([[ARC-07.01]]).

**You are estimating disk or PCIe transfer bottlenecks.** Compare PCIe link bandwidth (`lanes × per-lane rate`), IOPS, seek/rotation latency, and SSD write amplification ([[ARC-07.03]], [[ARC-07.04]]).

**Not this topic:** file system layouts and crash journaling live in [[OS-08]]; multicore cache coherence lives in [[ARC-08]].

### Waiting for a printer

You send a page to a printer. Should the processor keep asking whether the printer can accept more data?

It could check a status register repeatedly. Each check is cheap, but thousands of checks can crowd out useful work. With an interrupt the processor can return to your editor. The device signals when it needs attention and a handler deals with the event. For a very short wait, polling can still cost less than switching tasks.

## When you're stuck on a problem like this

1. **Check whether MMIO addresses are cached.** Caching a device status register causes an infinite loop reading a stale cached `0` forever ([[ARC-07.01]]).
2. **Count interrupts per second.** One interrupt per byte on a 10 Gbps link is over a billion interrupts/second—impossible without **DMA** and **interrupt coalescing / NAPI** ([[ARC-07.02]]).
3. **Verify byte vs bit rates on buses.** PCIe `GT/s` is gigatransfers/second *before* encoding overhead (e.g., 128b/130b on PCIe 3.0–5.0); network speeds are in `Gbps` (bits, not bytes!) ([[ARC-07.03]]).
4. **Separate HDD mechanical time from transfer time.** Reading 1,000 random 4 KiB blocks on an HDD takes ~10 seconds (seek-bound!), whereas reading 4 MiB sequentially takes ~25 ms ([[ARC-07.04]]).

### Three small cases

**A GPU driver stalls even though the card is advertised as PCIe 4.0 x16.** It is plugged into a motherboard slot wired only as `x4` (or running at Gen 3 speed), quartering peak bandwidth.

**An embedded driver writes `cmd = START; wait_ready();` and hangs.** The compiler cached `status` in a register, or the CPU reordered the write below the read. Marking MMIO pointers `volatile` and adding a memory barrier fixes both.

**An SSD slows down dramatically once 95% full.** Almost no free erased blocks remain, forcing the FTL's garbage collector to copy live pages constantly on every write (high **write amplification**).

### Which lesson to open

- Device controllers, MMIO vs PIO, uncacheable ordering: [[ARC-07.01]].
- Polling, interrupts, top/bottom halves, DMA, ring buffers: [[ARC-07.02]].
- Shared buses vs PCIe, NVMe, USB, SATA, coherence links: [[ARC-07.03]].
- Drivers, kernel I/O stack, HDD mechanics, SSD/FTL internals: [[ARC-07.04]].

## Cheat card

| Mechanism / Hardware | Key Property |
|---|---|
| MMIO | Normal load/store instructions; requires uncacheable page + barriers |
| PIO (x86) | Separate `in`/`out` address space (64K ports); legacy |
| Interrupt vs Polling | Interrupt saves CPU when idle; polling saves trap overhead at ultra-high rate |
| DMA | Device reads/writes RAM directly; CPU only sets descriptor ring + handles completion |
| PCIe Gen 3 / 4 / 5 | ~1 / ~2 / ~4 GB/s **per lane per direction** (full-duplex) |
| HDD random 4K | ~100 IOPS (~10 ms seek + rotation) |
| NVMe SSD random 4K | 100k–1M+ IOPS (~50–100 µs latency; huge queue depths) |
| SSD rule | Read/write in **pages** (4–16 KiB); erase only in **blocks** (2–16 MiB) |

**One sentence:** Fast I/O is all about letting devices move bulk data independently through DMA and modern serial links while interrupting the CPU as rarely as possible.
