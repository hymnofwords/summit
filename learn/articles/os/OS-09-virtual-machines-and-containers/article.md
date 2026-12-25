## The 60-second version

Modern clouds run thousands of isolated workloads on one physical server using two distinct isolation boundaries: **virtual machines** (virtualising **hardware**) and **containers** (isolating **OS processes**).

- **Hypervisors (VMs)** run full guest OSes (each with its **own kernel**). **Type 1** runs bare-metal (KVM, ESXi, Hyper-V, Xen); **Type 2** runs inside a host OS (VirtualBox, VMware Workstation). Classic x86 broke **Popek–Goldberg** trap-and-emulate until hardware extensions arrived ([[OS-09.01]]).
- **Hardware-assisted virtualisation** (`Intel VT-x`, `AMD-V`, ARM `EL2`) adds **root vs non-root modes**, transitions via **VM exits/entries** (`VMCS`), accelerates nested paging via **EPT/NPT** (2D page walk!), and isolates direct PCIe devices via **IOMMU** ([[OS-09.02]]).
- **Containers** are **ordinary Linux processes** sharing the **host kernel**, combined from three primitives: **namespaces** (what you can *see*: PID, MNT, NET, UTS, IPC, USER, CGROUP), **cgroups v2** (what you can *use*: CPU, RAM, I/O), and **OverlayFS** (copy-on-write layered images!) ([[OS-09.03]]).
- **Choosing wisely**: containers boot in milliseconds with tiny overhead yet share the kernel attack surface; VMs give strong hardware isolation; **microVMs** (`Firecracker`, `Kata`) and user-space kernels (`gVisor`) fuse VM-grade security with near-container startup speed ([[OS-09.04]]).

## Use this when

**You want to explain why Docker containers aren't "lightweight VMs."** Containers share one host kernel (no guest kernel, no hypervisor, no emulated BIOS/PCIe)—which is also why you can't natively run a Windows kernel container directly on a Linux kernel! ([[OS-09.03]], [[OS-09.04]]).

**You are debugging slow nested memory/I/O inside a VM.** Check **EPT/NPT** TLB misses (a 2D walk costs up to `4×4 + 4 + 4 = 24` memory reads on a cold miss!) and make sure drivers use **VirtIO** paravirtualised queues instead of slow emulated IDE/e1000! ([[OS-09.01]], [[OS-09.02]]).

**You are running untrusted multi-tenant code (serverless functions, CI runners, AI sandboxes).** Don't trust bare default containers alone—add **microVMs** (`Firecracker`), `gVisor`, or locked-down rootless + seccomp + user namespaces ([[OS-09.04]]).

**Not this topic:** base paging and TLBs live in [[OS-06]]; CI/CD deployment workflows live in [[SE-07]].

### Why a container can be so small

Two teams need different versions of a library. Each puts its program and preferred library into a container image. Why can both run without booting a second operating system?

The processes see different sets of files, so the same library path can lead to different versions. Their system calls still reach the same host kernel. If a team needs a feature that only a different kernel provides, adding files to the image will rarely help. A virtual machine can boot that other kernel.

## When you're stuck on a problem like this

1. **Remember the exact security boundary.** VM escape requires breaking a small hypervisor/VMM (e.g., KVM + QEMU/Firecracker); container escape can exploit *any* kernel syscall bug in the shared host Linux kernel! ([[OS-09.04]]).
2. **Count the worst-case 2D EPT page walk.** With 4-level guest and 4-level host tables, every guest table level itself needs a 4-level host walk $\implies$ **`4 × 4 + 4 + 4 = 24`** memory accesses on a full TLB miss (plus huge pages help massively!) ([[OS-09.02]]).
3. **In containers, verify `root` inside vs outside.** Without **user namespaces** (`rootless`), UID `0` inside the container **is UID `0` (real root!)** on the host kernel! ([[OS-09.03]], [[OS-09.04]]).
4. **Watch OverlayFS copy-up surprises.** Modifying 1 byte of a 500 MiB file sitting in a read-only lower image layer triggers **copy-up** of the whole 500 MiB file into the writable upper layer! ([[OS-09.03]]).

### Three small cases

**A container hits `OOMKilled (exit 137)` even though the host has 100 GiB free.** The container exceeded its **cgroup `memory.max`** cap—cgroup OOM killed it cleanly without touching any neighbour!

**A server VM runs 10× slower on disk I/O after restoring from an old template.** It booted with an emulated legacy SATA/IDE controller (dozens of expensive VM exits per I/O) instead of **VirtIO-blk / NVMe passthrough**!

**A developer runs `ps aux` inside a container and sees only `PID 1`.** The container sits in its own **PID namespace**—on the host, that exact same process still has a normal PID like `48219`!

### Which lesson to open

- Hypervisors, Type 1 vs 2, Popek–Goldberg, binary translation, VirtIO: [[OS-09.01]].
- VT-x/AMD-V, VM exits, VMCS, EPT/NPT 2D page walks, IOMMU: [[OS-09.02]].
- Linux namespaces, cgroups v2, OverlayFS layered images: [[OS-09.03]].
- VMs vs containers vs microVMs (Firecracker, Kata, gVisor) & hardening: [[OS-09.04]].

## Cheat card

| Feature | Virtual Machine | Container (Docker/Podman) | MicroVM (Firecracker) |
|---|---|---|---|
| Isolation boundary | **Hardware / Hypervisor** | Shared host OS kernel | **Hardware (KVM)**, minimal VMM |
| Own kernel? | **Yes** | **No** (shares host) | **Yes** (tiny stripped kernel) |
| Boot time | 10–60 seconds | ~50–500 ms | **~100–200 ms** |
| Memory overhead | Hundreds of MiB–GiB | **Few MiB** | **~5–10 MiB** |
| Runs different OS? | Yes (Windows on Linux) | No (Linux on Linux) | Yes |

**One sentence:** Virtual machines give every tenant its own computer; containers give every app its own tightly fenced process group sharing one kernel.
