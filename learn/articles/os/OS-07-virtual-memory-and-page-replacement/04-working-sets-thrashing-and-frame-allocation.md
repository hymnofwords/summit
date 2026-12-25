---
id: OS-07.04
title: "Working sets, thrashing and frame allocation"
level: L4
hard: true
prereqs: ["OS-07.02"]
cues: ["working set", "thrashing", "global vs local allocation", "page fault frequency", "PFF", "Linux page cache", "OOM killer", "swappiness"]
---

> [!story] Juggling too many plates
> A juggler can keep **5 plates** spinning effortlessly in the air (**CPU at 95%!**). Hand her a 6th plate and suddenly she drops plates nonstop, spending every second bending down to pick them up instead of actually spinning any (**thrashing — CPU drops to 2%, disk hits 100%!**). The only cure is *putting one plate down* (suspending or killing a process) so the rest fit comfortably in the air!

Even the smartest page replacement policy collapses if a system tries to run more active memory than physical RAM can hold.

### Frame allocation: global vs local

When multiple processes share $M$ physical frames:
- **Equal allocation**: give each of $n$ processes $M / n$ frames (unfair—gives a 2 MiB shell the same RAM as a 2 GiB compiler!).
- **Proportional allocation**: divide frames proportional to process size.
- **Local replacement**: when Process A faults, it may *only* evict one of **its own** frames (strong isolation, yet wastes idle frames sitting unused in Process B!).
- **Global replacement** *(standard in Linux/Windows/macOS)*: a faulting process can evict *any* frame across all processes—much higher RAM utilisation, yet one greedy process can steal frames from neighbours!

### Denning's Working Set Model

A process's **working set** $W(t, \Delta)$ is the set of distinct pages it referenced during the most recent $\Delta$ virtual memory accesses (its **active hot footprint**).

- **If $\sum_i |W_i| \le M$** (total active working sets fit in RAM): every process runs fast with rare page faults!
- **If $\sum_i |W_i| > M$** (exceeds physical RAM): **thrashing!**

```text
  CPU Util
    ^
    |          /---\
    |        /       \   <-- THRASHING! Every process faults constantly,
    |      /          \      steals frames from others, waits on disk!
    |    /              \
    |  /                  \________
    +----------------------------------> Degree of multiprogramming (# processes)
```

Notice the **death spiral** under naive global schedulers:
1. Total working sets barely exceed RAM $\implies$ processes start faulting heavily.
2. Faulting processes block on disk $\implies$ **CPU utilisation drops!**
3. A naive OS sees "low CPU usage" and launches *more* jobs $\implies$ even less RAM per process $\implies$ **instant total meltdown!**

### Preventing thrashing

1. **Working-set tracking**: suspend/swap out an entire process whenever $\sum |W_i| > M$ so the remaining processes fit cleanly!
2. **Page-Fault Frequency (PFF)**: monitor each process's fault rate directly:
   - Fault rate > upper threshold $\implies$ allocate it **more** frames (or swap out another process if RAM is full).
   - Fault rate < lower threshold $\implies$ reclaim excess frames safely!
3. **Linux OOM (Out-of-Memory) Killer**: when physical RAM + swap hit exhaustion (thanks to lazy overcommit), the kernel picks the process with the highest **`oom_score`** (heavy memory consumer, adjustable via `oom_score_adj`) and kills it with `SIGKILL` to save the rest of the system!
4. **Cgroups memory limits** ([[OS-09.03]]): containers cap their own RAM (`memory.max`) so a leaky container hits its own OOM limit instead of starving the entire host!

### The Unified Page Cache (why "free RAM" looks low on Linux!)

Linux follows the rule: **"unused RAM is wasted RAM."** Nearly all spare physical memory caches recent disk/file blocks (**page cache**). So `free -h` showing `200 MiB free` and `12 GiB buff/cache` is **completely healthy**—the instant an app demands RAM, Linux drops clean page-cache frames in microseconds! *(Watch **`available`**, not `free`!)*

### Common mistakes

> [!watch] Panicking when Linux `free` memory is near zero
> Always check the **`available`** column in `free -h`, which includes reclaimable page cache and slab memory!

> [!watch] Expecting switching from FIFO to LRU to cure severe thrashing
> No replacement algorithm can squeeze a 12 GiB hot working set into 8 GiB of RAM! Either **reduce active processes** or **buy more RAM**.

### Check yourself

<details class="answer">
<summary>Two processes have working sets of 6 GiB and 5 GiB on an 8 GiB RAM machine. What happens if both run actively at the same time?</summary>

$\sum |W_i| = 11\text{ GiB} > 8\text{ GiB}$ $\implies$ **severe thrashing!** Both constantly evict each other's hot pages to swap. Fix: run them sequentially (suspend one while the other finishes), use smaller chunks/streaming, or add RAM.
</details>

<details class="answer">
<summary>Why is **global** replacement riskier for multi-tenant performance isolation than **local** replacement (unless bounded by cgroups)?</summary>

One noisy process running a giant scan can evict hot working-set pages belonging to *every other* healthy process on the machine!
</details>
