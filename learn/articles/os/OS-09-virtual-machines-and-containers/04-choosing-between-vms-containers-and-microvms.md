---
id: OS-09.04
title: "Choosing between VMs, containers and microVMs"
level: L3
hard: false
prereqs: ["OS-09.02 (forward)", "OS-09.03"]
cues: ["VM vs container", "microVM", "Firecracker", "Kata Containers", "gVisor", "container escape", "rootless container", "seccomp", "Linux capabilities", "multi-tenant isolation"]
---

> [!story] Choosing a bike, a sedan, or an armoured van
> Commuting across town? A **container** is a sleek scooter—fast, tiny, parks anywhere, minimal protection in a crash. Moving hostile strangers across a border? A **VM** is an armoured van—heavier and slower to start, yet airtight walls keep everyone separated. A **microVM** (`Firecracker`) is a titanium cockpit stripped of stereo, leather seats, and cup holders—**starts in 125 ms** with **full hardware isolation**!

Production infrastructure rarely picks "always VMs" or "always containers." Understanding the exact **security vs density vs latency** frontier explains how modern clouds are actually built.

### Full architectural comparison

| Dimension | Traditional VM (QEMU/KVM, ESXi) | Container (Docker / containerd) | MicroVM (Firecracker / Kata) | User-space Kernel (gVisor) |
|---|---|---|---|---|
| **Isolation boundary** | **Hardware (`VT-x` + `EPT`)** | Shared host Linux kernel | **Hardware (`VT-x` + `EPT`)** | Intercepted syscalls in user-space Sentry |
| **Attack surface** | Hypervisor + emulated devices | **Entire host kernel** (hundreds of syscalls!) | **Tiny minimal VMM** (~50k LoC Rust, VirtIO only!) | Sentry + small subset of host syscalls |
| **Guest kernel?** | Yes (full OS) | **No** (shares host) | Yes (stripped Linux) | Simulated Go kernel |
| **Startup latency** | ~10–60 seconds | **~50–300 ms** | **~100–200 ms** | ~100–300 ms |
| **Memory overhead / unit** | Hundreds MiB – GiB | **~2–10 MiB** | **~5–15 MiB** | ~15–50 MiB |
| **Density (per server)** | Dozens | **Thousands** | **Thousands** | Hundreds–thousands |
| **Typical use case** | Windows/Linux pets, legacy OSes, strong tenancy | Microservices, trusted CI, Kubernetes pods | **Serverless (AWS Lambda, Fargate)**, untrusted AI code sandboxes | Multi-tenant K8s pods without nested VT-x |

### Why bare containers aren't enough for hostile multi-tenancy

Linux exposes **300–450+ system calls** (plus `io_uring`, eBPF, netfilter, filesystem drivers, etc.) through one giant shared kernel written in C. A single privilege-escalation bug in *any* reachable syscall lets an attacker break right out of a container (**container escape**) and own the host and **every other tenant's container**!

#### Hardening containers (defense in depth)

If you must run containers tightly isolated:
1. **Never run as real root**: drop to a non-root user + enable **User Namespaces / Rootless** mode so container UID 0 maps to an unprivileged host UID.
2. **Drop Linux capabilities**: drop all unneeded caps (`CAP_SYS_ADMIN` is practically root!), keep only e.g. `NET_BIND_SERVICE` if needed.
3. **`seccomp-bpf` allowlist**: block dangerous/rare syscalls (`ptrace`, `mount`, `reboot`, `bpf`, `io_uring_setup`, `kexec_load`).
4. **Read-only root filesystem** (`--read-only`) + AppArmor/SELinux MAC profiles.
5. **Never mount `/var/run/docker.sock`** inside untrusted containers—anyone with access to the Docker daemon socket can spawn `--privileged` root containers mounting the host `/`!

### How microVMs (`Firecracker`) won serverless

Traditional QEMU emulates decades of legacy PC hardware (floppy drives, PS/2 keyboards, IDE, PCI trees)—slow to boot and huge attack surface. AWS built **Firecracker** in Rust specifically for **Lambda & Fargate**:
- Uses standard Linux **KVM** hardware virtualisation (`VT-x`/`AMD-V`/`EPT`).
- Strips out BIOS, PCI, USB, audio, graphics—exposing **only 4 minimalist VirtIO devices** (block, net, vsock, balloon) plus serial console!
- Boots a fresh kernel + workload in **~125 ms** with **~5 MiB** RAM overhead per microVM—giving you **container economics** *with* **hardware VM boundaries**!

### Practical rule of thumb: *VMs contain tenants; containers package apps!*

Notice that in real cloud architectures, **containers usually run *inside* VMs or microVMs**:
- **Kubernetes** packs and deploys apps cleanly using container images (consistent dev-to-prod packaging, fast rollouts!).
- **VMs / microVMs** sit underneath separating untrusted customers from one another!

### Common mistakes

> [!watch] Running `docker run --privileged` in production to "fix a permission error"
> `--privileged` grants almost all kernel capabilities, full host `/dev` access, and disables seccomp/AppArmor—making escaping to host root trivial in one command!

> [!watch] Mounting a Kubernetes/Docker socket inside an agent or CI job
> Giving an untrusted build script access to `docker.sock` gives it **unrestricted root on the host node**.

### Check yourself

<details class="answer">
<summary>You are building an online code-judge / AI agent platform executing arbitrary untrusted code submitted by strangers. Which isolation choice fits best: plain Docker, Docker + non-root, or Firecracker microVMs (or gVisor)?</summary>

**Firecracker microVMs** (or **gVisor** / Kata Containers if nested virtualisation is unavailable)! Plain or even non-root Docker shares the entire host Linux kernel syscall surface—a single kernel bug compromises the whole host and every other user's code.
</details>

<details class="answer">
<summary>Why does running containers *inside* VMs combine the best of both worlds rather than being redundant?</summary>

**Containers** solve software packaging, dependency reproducibility, layered caching, and rapid autoscaling; **VMs/microVMs** enforce a hard CPU/EPT isolation boundary between mutually distrusting tenants or teams!
</details>
