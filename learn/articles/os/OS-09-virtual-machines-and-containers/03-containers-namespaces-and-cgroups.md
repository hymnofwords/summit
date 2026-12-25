---
id: OS-09.03
title: "Containers: Linux namespaces, cgroups and OverlayFS"
level: L3
hard: false
prereqs: ["OS-02.02", "OS-08.01"]
cues: ["container", "Docker", "OCI", "Linux namespaces", "PID MNT NET UTS IPC USER CGROUP", "cgroups v2", "control groups", "OverlayFS", "union filesystem", "copy-up", "chroot"]
---

> [!story] Apartment walls inside one building
> A virtual machine builds **separate detached houses**, each with its own foundation, plumbing, and heating system (**guest kernel**). A **container** rents **apartments inside one shared building**: everyone shares the same plumbing (**host Linux kernel**), yet **privacy screens (`namespaces`)** hide other apartments' rooms, **utility meters (`cgroups`)** cap how much electricity/water each tenant burns, and **transparent tracing sheets (`OverlayFS`)** let 20 apartments share one identical base blueprint while drawing personal changes on top!

A **Linux container** is **not** a special kernel object—it is an ordinary process (or process tree) wrapped in **three composable Linux kernel features**: **namespaces**, **cgroups**, and a **union filesystem (`OverlayFS`)** (plus security filters like `seccomp`/capabilities).

### 1. Namespaces: *what a process can see*

Each namespace wraps a global system resource so processes inside see their own private instance (`clone()` / `unshare()`):

| Namespace | Isolates | What the container sees |
|---|---|---|
| **`PID`** | Process IDs | Its own `PID 1` (cannot see or `kill` host processes!) |
| **`MNT`** | Mount points / filesystem tree | Its own `/` root filesystem (`pivot_root`) |
| **`NET`** | Network interfaces, IPs, ports, routing, firewall | Its own `eth0`, `localhost`, and port `80` (no conflicts!) |
| **`UTS`** | Hostname & domain name | Its own custom container hostname |
| **`IPC`** | System V IPC & POSIX message queues | Isolated shared memory / queues |
| **`USER`** | UIDs & GIDs mapping | Maps container `root (UID 0)` $\to$ **unprivileged host `UID 100000`**! |
| **`CGROUP`** | Cgroup hierarchy root view | Sees only its own cgroup subtree |
| **`TIME`** | Boot/monotonic clocks | Independent clock offsets (where supported) |

*(Notice: the `container` shares the host's `/proc`, kernel version `uname -r`, and system call table!)*

### 2. Control Groups (`cgroups v2`): *how much a process can use*

Namespaces alone wouldn't stop a runaway container from burning 100% of CPU and RAM and crashing the entire host! **cgroups** group processes hierarchically to **limit, account for, and isolate** physical resources:
- **`cpu.max`** (e.g., `200000 100000` = max 2.0 CPU cores) and **`cpu.weight`** (relative shares).
- **`memory.max`** (hard RAM cap $\to$ triggers **container-scoped OOM kill**, leaving the host safe!) and **`memory.high`** (soft throttle).
- **`io.max`**: caps block device read/write BPS and IOPS.
- **`pids.max`**: blocks **fork bombs** (`:(){ :|:& };:`) from exhausting host kernel PID tables!

### 3. OverlayFS: layered copy-on-write container images

Suppose you run **50 containers** based on a 200 MiB Ubuntu image. Storing 50 copies would burn 10 GiB! **OverlayFS** stacks read-only **image layers (`lowerdir`)** underneath one tiny writable **container layer (`upperdir`)**, presenting a single unified **`merged`** view:

```text
  [  merged view (what container sees at /)  ]
                       ^
  +--------------------+--------------------+
  |  upperdir (RW, thin per-container diff) |  <-- new writes, modified copies, whiteouts (deletes!)
  +-----------------------------------------+
  |  lowerdir layer 3 (RO: app code)        |  \
  |  lowerdir layer 2 (RO: Python + libs)   |   > shared identically in RAM & disk across 50 containers!
  |  lowerdir layer 1 (RO: base OS libs)    |  /
  +-----------------------------------------+
```

- **Reading**: searches top-down (`upperdir` $\to$ `lowerdir`). Hits share the **exact same host page cache frames**!
- **Modifying a lower file**: triggers **copy-up**—copies the *entire* file into `upperdir`, then modifies the copy! (Read-only lower layers stay immutable forever.)
- **Deleting a lower file**: writes a special **whiteout** character device (`0/0`) into `upperdir` hiding the lower file!

*(For heavy database writes, always mount a real **volume/bind mount** bypassing OverlayFS copy-up overhead!)*

### Common mistakes

> [!watch] Assuming `chroot` provides security isolation
> Legacy `chroot` only changes the path resolution of `/`—a root process inside `chroot` can easily escape! Real containers combine `pivot_root`, mount/PID/user namespaces, dropped capabilities, and `seccomp`.

> [!watch] Putting database data files inside a container's writable `upperdir`
> Deleting the container destroys `upperdir`—**wiping your database!** Plus OverlayFS copy-up slows writes. Always store persistent mutable data in dedicated **volumes**.

### Check yourself

<details class="answer">
<summary>Which Linux primitive prevents a single container from launching a fork bomb or eating all 128 GiB of host RAM?</summary>

**cgroups v2** (`pids.max` stops fork bombs; `memory.max` caps RAM and scopes OOM kills inside the container!). Namespaces only hide resources; they don't enforce quotas.
</details>

<details class="answer">
<summary>Why does deleting a 1 GiB file baked into a Docker base layer (`rm /big` in a later `RUN` step) *not* shrink the final container image size?</summary>

Because image layers are **immutable**! The later layer merely adds a **whiteout marker** hiding `/big`—the original 1 GiB still sits inside the lower layer! Remove temp caches inside the **same** `RUN` layer that created them.
</details>
