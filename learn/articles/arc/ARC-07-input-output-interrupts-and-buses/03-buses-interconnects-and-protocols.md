---
id: ARC-07.03
title: "Buses, interconnects and modern protocols"
level: L3
hard: false
prereqs: ["ARC-07.02"]
cues: ["shared bus", "point-to-point interconnect", "PCIe", "PCIe lanes", "bandwidth vs latency", "NVMe", "SATA", "USB", "serial vs parallel bus", "clock skew", "NUMA interconnect"]
---

> [!story] From one party-line phone to a switched exchange
> A classic **shared bus** was like a 1920s party-line telephone: every device hung off the same bundle of copper wires, and only *one* could talk at a time while everyone else waited. Modern **point-to-point interconnects** like PCIe are a switched telephone exchange: every device gets its own private high-speed pair of lanes, letting an SSD, GPU, and network card talk simultaneously at full speed.

The physical plumbing joining CPU cores, RAM, and peripherals dictates peak system bandwidth and latency.

### Why serial point-to-point beat wide parallel buses

Old standards (ISA, PCI, IDE/PATA, parallel SCSI) pushed 32 or 64 bits side by side across parallel copper traces. Counterintuitively, pushing more frequency broke parallel buses due to:
1. **Clock skew**: slightly unequal wire lengths caused bit 0 and bit 31 to arrive out of step at high GHz.
2. **Crosstalk**: adjacent parallel wires interfered electromagnetically.
3. **Shared-bus contention**: adding more devices slowed *every* device down (higher capacitive load + arbitration waits).

Modern links (**PCIe, SATA, USB, Ethernet, DisplayPort, DDR** techniques) switched to **differential high-speed serial lanes** with **embedded clocks** (recovered from transitions via encoding like `8b/10b` or `128b/130b`)! Fewer pins, zero inter-lane clock skew (each lane aligns independently), and vastly higher gigahertz rates!

### PCI Express (PCIe): the motherboard backbone

PCIe is a **packet-switched, full-duplex, point-to-point tree** anchored at the **Root Complex** (built into modern CPUs). Each **lane** consists of two differential pairs: one TX (send), one RX (receive), combined into widths of `x1`, `x4`, `x8`, or `x16`.

| PCIe Gen | Line Rate (`GT/s`) | Encoding | Practical Bandwidth / Lane (one direction) | `x4` (NVMe SSD) | `x16` (GPU) |
|---|---:|---|---:|---:|---:|
| **Gen 3.0** | 8 GT/s | 128b/130b | ~0.985 GB/s | ~3.94 GB/s | ~15.8 GB/s |
| **Gen 4.0** | 16 GT/s | 128b/130b | ~1.969 GB/s | ~7.88 GB/s | ~31.5 GB/s |
| **Gen 5.0** | 32 GT/s | 128b/130b | ~3.938 GB/s | ~15.75 GB/s | ~63.0 GB/s |
| **Gen 6.0** | 64 GT/s | PAM4 + FLIT | ~7.56 GB/s | ~30.25 GB/s | ~121 GB/s |

*(Because PCIe is **full-duplex**, bidirectional total bandwidth is double the one-direction numbers above!)*

### Comparing common I/O protocols

| Protocol | Primary Use | Typical Topology | Rough Peak Bandwidth |
|---|---|---|---|
| **NVMe** (over PCIe) | Fast SSDs | Direct PCIe lanes (`x4`) | 4–14+ GB/s; huge queue depths (64k queues × 64k cmds) |
| **SATA III** (AHCI) | Legacy HDDs / budget SSDs | Point-to-point from chipset | ~600 MB/s (6 Gbps, 1 queue of 32 cmds) |
| **USB 3.x / USB4** | Hot-plug external devices | Tree via hubs | 5 Gbps (3.0) to 40–80 Gbps (USB4) |
| **I2C / SPI** | Tiny board sensors, flash | Low-pin-count chip-to-chip | ~100 kHz–50 MHz |
| **UPI / Infinity Fabric / NVLink** | Multi-socket coherence / multi-GPU | High-speed mesh/ring | 50–900+ GB/s |

Notice the dramatic contrast between **AHCI/SATA** (designed for spinning disks: 1 queue, 32 entries, ~600 MB/s cap) and **NVMe** (designed for flash over PCIe: minimal CPU overhead, tens of thousands of queues, direct DMA to CPU Root Complex).

### Bandwidth vs latency

- **Bandwidth (throughput)**: bytes transferred per second (e.g., `63 GB/s`). Dominates large sequential copies (loading game textures, streaming video).
- **Latency**: time from requesting 1 byte until it arrives (e.g., `~1 µs` PCIe round trip). Dominates small random requests, locks, and sync RPCs.

Doubling PCIe lanes (`x4` → `x8`) **doubles bandwidth**, yet barely reduces **latency** at all—just like doubling highway lanes lets more cars arrive per hour without making a single car's trip shorter!

### Common mistakes

> [!watch] Confusing `GT/s` with `GB/s` or `Gbps` with `GB/s`
> Eight bits make a byte, and line encodings (`8b/10b` loses 20%, `128b/130b` loses ~1.5%) take another cut. Always convert units before comparing specs!

> [!watch] Putting an `x16` card in a chipset-attached slot
> Slots wired through the motherboard chipset (PCH) share a single DMI/PCIe `x4` or `x8` uplink to the CPU—putting two fast NVMe drives or a GPU there bottlenecks them against each other.

### Check yourself

<details class="answer">
<summary>What is the approximate maximum *one-way* payload bandwidth of a PCIe Gen 4.0 x4 NVMe SSD (128b/130b encoding)?</summary>

$4 \text{ lanes} \times 16 \text{ GT/s} \times \frac{128}{130} \times \frac{1\text{ byte}}{8\text{ bits}} \approx \mathbf{7.88\text{ GB/s}}$ (typically ~7.0–7.5 GB/s after packet header overhead).
</details>

<details class="answer">
<summary>Why can PCIe Gen 5 run 4× faster than PCIe Gen 3 while using fewer total copper wires than an old 64-bit PCI bus?</summary>

Serial differential signalling eliminates inter-wire clock skew, rejects electromagnetic noise, and runs point-to-point with no shared-bus capacitance or arbitration overhead.
</details>
