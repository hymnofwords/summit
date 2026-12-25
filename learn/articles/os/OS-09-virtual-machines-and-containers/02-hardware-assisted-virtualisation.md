---
id: OS-09.02
title: "Hardware-assisted virtualisation: VT-x, EPT and IOMMU"
level: L4
hard: true
prereqs: ["OS-09.01", "OS-06.04"]
cues: ["Intel VT-x", "AMD-V", "VMX root", "VMX non-root", "VMCS", "VM exit", "VM entry", "EPT", "NPT", "second-level address translation", "2D page walk", "IOMMU", "SR-IOV", "device passthrough"]
---

> [!story] Adding a basement under Ring 0
> Classic Ring 0–3 forced hypervisors and guest OSes to awkwardly argue over who owned Ring 0. In 2005–2006, Intel (`VT-x`) and AMD (`AMD-V`) added a clean new floor **underneath** the whole building (**VMX root mode**, or "Ring -1" conceptually, and `EL2` on ARM)—giving the guest OS its own private Rings 0–3 completely undisturbed while the hypervisor supervises quietly from below!

Hardware-assisted virtualisation eliminated binary translation, streamlined trap-and-emulate, and brought virtualised CPUs and memory close to native bare-metal speed.

### CPU virtualisation: Root vs Non-Root & VMCS

Intel `VT-x` (AMD `AMD-V` calls the equivalent structure `VMCB`; ARM uses `EL2`) introduces two orthogonal operating modes:
- **VMX Root Mode**: hypervisor runs here (full real hardware control).
- **VMX Non-Root Mode**: **guest** runs here—with its **own full Ring 0 (guest kernel) and Ring 3 (guest apps)**!

Transitions are governed by an in-memory hardware control block called the **VMCS** (Virtual Machine Control Structure):
1. **`VM Entry` (`VMLAUNCH`/`VMRESUME`)**: CPU loads guest registers, `CR3`, `PC`, and exits into non-root mode.
2. **Normal guest execution** (including guest syscalls `Ring 3 <-> Ring 0` inside the guest!): **runs straight on hardware with zero hypervisor involvement!**
3. **`VM Exit`**: only when the guest executes a configured sensitive event (e.g., `CPUID`, I/O port/MMIO, `HLT`, EPT fault, external host IRQ), CPU atomically saves guest state into `VMCS`, switches back to Root Mode, and records the exit reason!

*(Note: a `VM Exit + Entry` round trip still costs hundreds to ~1,000+ CPU cycles—far heavier than a plain syscall!)*

### Memory virtualisation: **EPT / NPT** (2D Page Tables)

A guest OS believes it manages **Guest Virtual (`GVA`) → Guest Physical (`GPA`)** page tables. Yet the real machine only has **Host Physical (`HPA`)** RAM!

Early software **shadow page tables** forced expensive VM exits on every guest page-table edit. Modern hardware adds **SLAT (Second-Level Address Translation)**—called **EPT** (Extended Page Tables, Intel) or **NPT** (Nested Page Tables, AMD):

```text
  Stage 1 (guest page tables, CR3):   GVA  ----->  GPA
  Stage 2 (host EPT table, EPTP):     GPA  ----->  HPA
```

#### The hidden cost of EPT: the **2D page walk**!

On a **TLB hit**, translation costs zero extra cycles (cached `GVA -> HPA`, tagged by **VPID**!). On a **full TLB miss**, however, **every single guest page-table memory read** (`GVA` → `GPA` of `PML4`, `PDPT`, `PD`, `PT`, **plus** the final data access = 5 accesses) **itself requires a 4-level host EPT walk!**

- Worst-case cold TLB miss memory reads:
  $$(4 + 1) \times 4 + 4 = \mathbf{24\text{ memory accesses}}$$
  *(4 guest-table reads × 4 EPT reads each = 16, plus 4 guest-table reads themselves, plus 4 EPT reads for the final data address!)*
- *Real mitigation*: aggressive **huge pages (`2 MiB` / `1 GiB`)** inside *both* guest and host shrink depth and dramatically widen TLB reach—and CPU page-walk caches absorb upper levels!

### I/O virtualisation: **IOMMU** and **SR-IOV**

Passing a real physical GPU or 100 Gbps NIC directly to a VM for zero-overhead DMA (`VFIO`) introduces a massive security danger: **a buggy or malicious guest could program the NIC's DMA engine to overwrite the hypervisor's RAM!**

The **IOMMU** (Intel `VT-d`, AMD-Vi, ARM `SMMU`) acts as an **MMU for DMA devices**:
- Translates every device DMA `GPA -> HPA` through safe isolated page tables and blocks unauthorised RAM regions!
- Remaps device interrupts cleanly straight to the right vCPU!
- **SR-IOV** lets one physical PCIe card present dozens of hardware **Virtual Functions (VFs)**—giving 32 VMs each their own near-bare-metal slice of one physical NIC or NVMe controller!

### Common mistakes

> [!watch] Assuming guest syscalls (`read`/`write`) always cause a VM exit
> With VT-x/AMD-V, guest Ring 3 $\to$ guest Ring 0 syscalls stay completely inside VMX non-root mode—zero VM exit unless the guest kernel then touches hardware/MMIO!

> [!watch] Enabling GPU/PCIe passthrough without an IOMMU
> Without IOMMU translation and isolation, a guest VM with direct DMA access can read or overwrite **every byte of host and neighbour-VM RAM**!

### Check yourself

<details class="answer">
<summary>Verify the worst-case TLB-miss memory access count for a **3-level** guest table running on a **3-level** host EPT (excluding the final data read itself vs including it).</summary>

For each of the `3` guest table lookups, reading its `GPA` requires `3` EPT lookups + `1` read of the guest entry itself = `4` accesses (`3 × 4 = 12`). Then translating the final data `GPA -> HPA` takes `3` EPT lookups (`12 + 3 = 15` translation reads), plus `1` final data access = **16 total**! (Using the formula: `(G + 1) * (H + 1) - 1 = 4*4 - 1 = 15` translation reads, `+1` data = `16`. Check our 4×4 case: `5*5 - 1 = 24` translation reads, `+1` data = `25`!)
</details>

<details class="answer">
<summary>What is the role of **VPID** (Virtual Processor ID) in Intel VT-x?</summary>

VPID tags TLB entries with which VM they belong to (just like **ASID/PCID** for processes in [[OS-06.03]]!)—preventing full TLB flushes on every VM exit and VM entry!
</details>
