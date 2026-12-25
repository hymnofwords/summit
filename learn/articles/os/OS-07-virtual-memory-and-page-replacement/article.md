## The 60-second version

Virtual memory lets programs address more space than physical RAM holds, load executables lazily, and map files straight into pointers—using **disk/swap** as backing store behind RAM.

- **Demand paging**: pages load into RAM *only* on first access, triggering a **page fault** trap. The OS validates the access, allocates a frame (evicting one if RAM is full), reads data from disk (or zeroes it), updates the PTE, and **retries the faulting instruction** ([[OS-07.01]]).
- **Replacement policies**: **OPT (Belady's MIN)** is the theoretical lower bound; **FIFO** is simple yet can evict hot pages; **LRU** exploits temporal locality; **Clock (second-chance)** cheaply approximates LRU in real OSes using the hardware **Accessed (`A`/`R`)** and **Dirty (`D`/`M`)** bits ([[OS-07.02]]).
- **Belady's anomaly**: giving **FIFO** *more* frames can paradoxically cause *more* page faults! **Stack algorithms** (`OPT`, `LRU`) satisfy the inclusion property and **never** suffer Belady's anomaly ([[OS-07.03]]).
- **Working sets & thrashing**: if the sum of active **working sets** exceeds physical RAM, processes steal each other's frames and spend 99% of time waiting on disk (**thrashing**). Fix by suspending processes, throttling allocations, or killing a hog (**OOM killer**) ([[OS-07.04]]).

## Use this when

**You are tracing page faults for `FIFO`, `LRU`, `OPT`, or `Clock` on a reference string.** Track frames column by column, mark hits vs faults carefully, and double-check clock hand movement ([[OS-07.02]]).

**A Linux box freezes with 100% disk I/O and low CPU usage.** Classic **thrashing / swap storm**—working set exceeded RAM ([[OS-07.04]]).

**You wonder why `malloc(10 GiB)` succeeds instantly on an 8 GiB laptop.** **Overcommit + demand paging**: no physical frames are actually allocated until you touch each 4 KiB page! ([[OS-07.01]]).

**Not this topic:** page table hardware, VPN/PFN math, and TLBs live in [[OS-06]].

### Which page leaves?

A memory with room for two pages sees A, B, A, C, A. Pause just before C. Both slots are full. Which page has been here longest, and which has gone untouched longest?

A arrived first, but you just used it. B arrived later and has been idle longer. First-in first-out removes A, so the final A causes another miss. Least recently used removes B, so the final A is a hit. The middle visit to A is the detail that separates the policies.

## When you're stuck on a problem like this

1. **Remember the two kinds of page faults:** **minor (soft)** faults need *zero* disk I/O (zero-page, COW, page already in page cache); **major (hard)** faults hit disk/SSD (~100 µs–10 ms!) ([[OS-07.01]]).
2. **In Clock algorithm, remember when the `A`/`R` bit gets cleared.** Only when the clock hand sweeps past a frame whose bit is `1`—clearing it to `0` gives it a "second chance" and advances the hand ([[OS-07.02]]).
3. **Never confuse Belady's *MIN (OPT)* with Belady's *anomaly*.** OPT is optimal and immune; **FIFO** suffers Belady's anomaly ([[OS-07.03]]).
4. **Always check Effective Access Time under page faults.** Even a **0.1%** major page-fault rate against a 5 ms HDD adds `5,000 ns` to a `100 ns` RAM read (**50× slower!**) ([[OS-07.01]]).

### Three small cases

**A brand-new program starts in 5 ms even though its binary is 200 MB.** Demand paging maps the binary lazily and only faults in the few pages actually executed at startup.

**Giving FIFO 4 frames on `1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5` causes *10* faults vs *9* faults on 3 frames.** Classic Belady's anomaly!

**A single `for` loop writes 1 byte per 4 KiB across a 10 GiB `malloc` and triggers the OOM killer.** `malloc` promised virtual space lazily; touching each page triggered a minor fault demanding real physical frames until RAM + swap ran dry.

### Which lesson to open

- Demand paging, page-fault lifecycle, swap, `mmap`, zero-page/COW: [[OS-07.01]].
- OPT, FIFO, LRU, Clock, Enhanced Clock, LFU + worked trace: [[OS-07.02]].
- Belady's anomaly proof, stack algorithms, LRU approximations: [[OS-07.03]].
- Working set, thrashing, PFF, Linux page cache & OOM killer: [[OS-07.04]].

## Cheat card

| Algorithm | Evicts | Belady Anomaly? | Real-World Use |
|---|---|---|---|
| **OPT (MIN)** | Used farthest in the future | No (stack alg) | Theoretical benchmark only |
| **FIFO** | Oldest *loaded* page | **Yes!** | Almost never alone |
| **LRU** | Longest *unused* page | No (stack alg) | Ideal model; approximated in OSes |
| **Clock** | First page with `R=0` (clears `R=1→0`) | No (approx LRU) | Classic OS page replacement |
| **Enhanced Clock** | Prefers `(R=0, M=0)` clean pages over dirty | — | Saves disk writebacks |
| **Linux MGLRU / 2Q** | Active/Inactive lists protecting hot set | — | Modern Linux kernels |

**One sentence:** Demand paging makes RAM feel bigger than it is—right up until your active working set stops fitting, at which point swapping collapses performance by a thousandfold.
