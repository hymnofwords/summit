---
id: ARC-07.04
title: "Device drivers and storage hardware: HDD vs SSD"
level: L3
hard: false
prereqs: ["ARC-07.03"]
cues: ["device driver", "kernel IO stack", "HDD", "seek time", "rotational latency", "SSD", "NAND flash", "FTL", "flash translation layer", "write amplification", "wear leveling", "TRIM"]
---

> [!story] The vinyl record vs the giant notebook with thick erasers
> An **HDD** is a stack of spinning records: jumping to a random track means physically swinging a needle across the disc and waiting for the song to spin underneath. An **SSD** has zero moving parts—instant jumps anywhere—yet its flash pages behave like ink you can write cleanly once, and to change one word you must white out an **entire chapter (block)** at once!

Software above the hardware sees neat numbered **logical blocks (LBAs)**—usually 512 B or 4 KiB each—thanks to **device drivers** and smart drive controllers.

### The kernel I/O stack and device drivers

```text
  Application:  read(fd, buf, 4096)
       v
  VFS / Page Cache (caches hot blocks in RAM)
       v
  File System (ext4, NTFS, APFS: maps file offset -> LBA)
       v
  Block Layer & I/O Scheduler (merges/reorders requests, blk-mq)
       v
  Device Driver (nvme, ahci, usb-storage: speaks exact MMIO/DMA protocol)
       v
  Hardware Controller (executes command, fires DMA + IRQ)
```

**Device drivers** expose a uniform interface upward (block `read`/`write`, character `open`/`read`/`write`/`ioctl`, network `send`/`recv`) while isolating model-specific quirks underneath. Because drivers usually run in **kernel mode (Ring 0)**, a buggy driver can crash the entire operating system! (User-space driver frameworks like FUSE, VFIO, and DPDK trade slight overhead for safety or bypass-kernel speed.)

### HDD mechanics: why random access is painfully slow

A Hard Disk Drive stores bits magnetically on spinning **platters** (typically 5,400 or 7,200 RPM) divided into concentric **tracks** and **sectors**:

$$\text{Random Access Time} = T_{\text{seek}} + T_{\text{rot}} + T_{\text{transfer}}$$

- **Seek time ($T_{\text{seek}}$)**: moving the mechanical arm to the right track (~3–10 ms average).
- **Rotational latency ($T_{\text{rot}}$)**: average half-rotation waiting for the sector to spin under the head!
  - At **7,200 RPM**: 1 revolution = $60 / 7200 = 8.33\text{ ms} \implies$ average half-rotation = **4.17 ms**.
- **Transfer time ($T_{\text{transfer}}$)**: reading bytes sequentially (~150–250 MB/s on outer tracks). Reading 4 KiB takes just **~0.02 ms**!

#### Worked example: sequential vs random 4 KiB reads on 7,200 RPM HDD

Suppose `seek = 5 ms`, `avg rotation = 4.17 ms`, `transfer rate = 200 MB/s`.
- **Random 4 KiB read**: $5 + 4.17 + 0.02 = \mathbf{9.19\text{ ms}}$ $\implies$ effective speed = $4\text{ KiB} / 9.19\text{ ms} \approx \mathbf{0.44\text{ MB/s}}$ (**~109 IOPS**)!
- **Sequential 4 MiB read**: pay seek+rotation once + $4 / 200 = 20\text{ ms}$ transfer $\implies 29.19\text{ ms}$ (**~137 MB/s**—**300× faster!**).

### SSD internals: NAND flash and the FTL

Solid-State Drives store charge inside floating-gate / charge-trap NAND flash transistors. Three hardware constraints define every SSD:

1. **Read/write unit = page** (typically 4–16 KiB).
2. **Erase unit = block** (typically 128–512+ pages = **2–16 MiB**). You **cannot overwrite a page in place**; you must write to an erased page, and erasing resets an *entire multi-megabyte block*.
3. **Finite endurance (P/E cycles)**: each block wears out after ~1,000–3,000+ program/erase cycles (TLC/QLC flash; higher for SLC/enterprise).

To hide this from the OS, an onboard ARM controller runs the **Flash Translation Layer (FTL)**—a miniature log-structured remapping layer!

- **Out-of-place writes**: modifying logical block `LBA 42` writes the new bytes to a *fresh erased page*, updates an internal **logical-to-physical map**, and marks the old page *invalid (stale)*.
- **Garbage collection (GC)**: when free blocks run low, GC picks a block full of stale pages, **copies its remaining valid pages** to a new block, and erases the old block. The ratio of *actual flash writes* to *OS requested writes* is **write amplification** (ideally near 1; worsens badly when drive is nearly full!).
- **Wear leveling**: spreads erases evenly across all physical blocks so hot metadata doesn't burn out one spot early.
- **TRIM / Discard**: when you delete a file, the OS notifies the SSD via `TRIM` so the FTL stops preserving dead deleted pages during GC!

### HDD vs SSD at a glance

| Metric | 7,200 RPM HDD | NVMe Gen 4 SSD |
|---|---|---|
| Random 4 KiB read latency | ~8–12 ms | ~50–100 µs (**~100× lower**) |
| Random 4 KiB IOPS | ~100 IOPS | 500,000–1,000,000+ IOPS |
| Sequential bandwidth | ~150–250 MB/s | 3,500–7,500 MB/s |
| Internal parallelism | 1 mechanical head | Many NAND channels & dies |
| Main weakness | Mechanical seek/shock | Write amplification, finite P/E cycles, cost/TB |

### Common mistakes

> [!watch] Defragmenting an SSD
> Defragmentation makes sense on HDDs (making files physically contiguous avoids seeks). On an SSD, random reads are nearly free and the FTL scrambles physical placement anyway—defragmenting merely wastes precious P/E erase cycles!

> [!watch] Filling an SSD to 99% capacity
> Leaving ~10–20% **free space (over-provisioning)** gives garbage collection room to operate efficiently, preventing severe write-amplification slowdowns and early wear.

### Check yourself

<details class="answer">
<summary>What is the average rotational latency of a 10,000 RPM HDD?</summary>

One rotation = $60{,}000\text{ ms} / 10{,}000 = 6.0\text{ ms}$. Average wait is half a rotation = **3.0 ms**.
</details>

<details class="answer">
<summary>Why does the OS sending a `TRIM` command improve both SSD speed and lifespan?</summary>

Without `TRIM`, the FTL thinks deleted file blocks still hold valid user data and faithfully copies them over and over during garbage collection—wasting space, bandwidth, and flash erase cycles!
</details>
