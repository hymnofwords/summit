---
id: OS-09.01
title: "Virtualisation concepts, hypervisors and trap-and-emulate"
level: L3
hard: false
prereqs: ["OS-01.02", "ARC-03.04"]
cues: ["virtual machine", "hypervisor", "VMM", "Type 1 hypervisor", "Type 2 hypervisor", "KVM", "Popek Goldberg", "trap and emulate", "sensitive vs privileged", "binary translation", "paravirtualisation", "VirtIO"]
---

> [!story] The stage actor who plays the monarch
> An operating system kernel expects to sit on the throne (**Ring 0**) and command the hardware directly. A **hypervisor (VMM)** puts the guest kernel on a replica stage (**deprive it of Ring 0!**): every time the guest reaches for a real royal sceptre (page table base, interrupt flag, I/O port), it silently traps backstage to the hypervisor, which updates the *replica* state while keeping the *real* palace safe for all the other guests!

**Virtualisation** runs multiple independent operating systems simultaneously on one physical machine by multiplexing CPU, memory, and I/O safely via a **hypervisor** (Virtual Machine Monitor, **VMM**).

![Architecture comparison between virtual machines (separate guest OS kernels on a hypervisor) and containers (shared host kernel isolated with namespaces and cgroups).](img/overview.svg)

### Type 1 vs Type 2 Hypervisors

| Type | Architecture | Examples | Strengths / Use |
|---|---|---|---|
| **Type 1 (Bare-metal)** | Runs **directly on hardware** (below all guest OSes) | VMware ESXi, Xen, Hyper-V, **Linux KVM** *(turns the Linux kernel itself into a Type-1 hypervisor!)* | Maximum speed, low overhead; **cloud & data centres** |
| **Type 2 (Hosted)** | Runs as a regular application **on top of a host OS** | VirtualBox, VMware Workstation, Parallels | Easy desktop setup; extra host OS layer adds overhead |

### Classic Trap-and-Emulate & Popek–Goldberg Criteria

How do you run guest OS instructions natively at full CPU speed *without* letting the guest take over the real machine?
- Run guest **user apps** in Ring 3 and the guest **kernel** in a *de-privileged* mode (e.g., Ring 1).
- Normal ALU ops run straight on silicon at 100% speed!
- **Privileged instructions** trap automatically into the hypervisor (**trap-and-emulate**): the hypervisor checks the request, updates the guest's **virtual CPU state**, and resumes the guest!

Popek and Goldberg (1974) proved an ISA is cleanly virtualisable via trap-and-emulate **if and only if every *sensitive* instruction** (one that reads or alters hardware configuration/privilege) **is a subset of *privileged* instructions** (one that traps in non-privileged mode)!

#### Why classic x86 broke Popek–Goldberg!

Classic 32-bit x86 had **17 sensitive yet unprivileged instructions** (for instance `POPF`, which silently *ignored* changing the interrupt flag in Ring 1 instead of trapping, and `SGDT`/`SIDT`, which exposed real descriptor registers!).

Before hardware virtualisation arrived in 2005–2006, engineers used two clever workarounds:
1. **Dynamic binary translation** (early VMware): scan guest kernel basic blocks on the fly and rewrite those 17 problematic instructions into safe trap stubs! High compatibility, zero guest OS changes, yet complex and slower.
2. **Paravirtualisation** (early Xen): modify the guest OS kernel source code so instead of running bad privileged instructions or slow emulated hardware, it makes clean explicit **hypercalls** directly to the hypervisor!

### Paravirtualised I/O: **VirtIO**

Even today with hardware CPU virtualisation ([[OS-09.02]]), emulating a real 1995 IDE disk or Intel e1000 network card register-by-register triggers **hundreds of slow VM exits per packet/block**!

Modern clouds (**AWS, GCP, Azure, QEMU/KVM**) use **VirtIO** paravirtualised device drivers: guest and host share lockless **DMA ring buffers (`virtqueues`)** directly in memory, cutting I/O traps down to near bare-metal speeds!

### Common mistakes

> [!watch] Saying Linux KVM is a "Type 2" hypervisor
> KVM (`Kernel-based Virtual Machine`) runs *inside* the Linux kernel at Ring 0/VMX-root with direct hardware scheduling and memory management—widely classified as **Type 1** (and powering most of AWS/GCP!).

> [!watch] Running a VM without VirtIO/paravirtualised drivers
> Emulating legacy hardware devices burns huge CPU time in VM exits on every network packet and disk write. Always install VirtIO or vendor guest drivers!

### Check yourself

<details class="answer">
<summary>Explain why `POPF` on classic x86 violated the Popek–Goldberg virtualisation theorem.</summary>

`POPF` is **sensitive** (it tries to modify the CPU's interrupt-enable flag `IF`). When executed in Ring 1 instead of Ring 0, classic x86 **silently dropped the change** instead of trapping—so the hypervisor never knew the guest kernel tried to disable/enable interrupts!
</details>

<details class="answer">
<summary>Why is paravirtualised I/O (`VirtIO`) dramatically faster than emulating a legacy hardware network card?</summary>

An emulated hardware device forces a slow VM exit on every individual register read/write. `VirtIO` batches descriptors in shared guest/host ring buffers (`virtqueues`) and notifies the host once per batch!
</details>
