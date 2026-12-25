---
id: OS-04.01
title: "Race conditions and the critical section problem"
level: L3
hard: false
prereqs: ["OS-02.03"]
cues: ["race condition", "data race", "lost update", "critical section", "mutual exclusion", "progress", "bounded waiting", "Peterson's algorithm", "atomicity"]
---

> [!story] Two tellers updating one paper balance sheet
> Two bank tellers read Account #42's balance at the same moment: **$100**. Teller A wants to deposit **$50**, computes `$150`, and walks toward the sheet. Teller B wants to deposit **$20**, computes `$120`, writes `$120` down first, and leaves. Teller A arrives and overwrites `$120` with `$150`! **$20 just vanished into thin air** because checking and updating were not protected as one indivisible step.

A **race condition** happens when program correctness depends on the unpredictable timing/interleaving of threads. A **data race** is the specific case where two threads access the *same memory location* concurrently without synchronisation and at least one access is a **write**.

![Comparison of Mutex/Spinlock, Counting Semaphore, and Monitor with Condition Variable wait queue.](img/overview.svg)

### Worked interleaving: the lost update

Even a single innocent line like `balance += 1` compiles to **three separate machine instructions**:
```asm
ld   t0, 0(addr)     # 1. read
addi t0, t0, 1       # 2. modify
sd   t0, 0(addr)     # 3. write
```

Start: `balance = 100`. Thread 1 and Thread 2 each run `balance += 1`:

| Time | Thread 1 | Thread 2 | Memory `balance` |
|---|---|---|---|
| 1 | `ld t0` $\to$ `100` | | 100 |
| 2 | `addi t0` $\to$ `101` | *(timer interrupt!)* | 100 |
| 3 | | `ld t0` $\to$ `100` | 100 |
| 4 | | `addi t0` $\to$ `101` | 100 |
| 5 | | `sd t0` | **101** |
| 6 | `sd t0` | | **101** *(expected 102!)* |

That piece of code reading and mutating shared state (`balance += 1`) is a **critical section**.

### The three requirements of a correct solution

Any algorithm solving the critical-section problem for $N$ threads must satisfy:

1. **Mutual exclusion**: at most **one** thread may execute inside the critical section at any instant.
2. **Progress**: if no thread is inside the critical section and some threads want to enter, one of them must eventually be allowed in—no pointless indefinite postponement caused by threads *outside* the critical section.
3. **Bounded waiting** (no starvation): once Thread A requests entry, there is a finite upper bound on how many times *other* threads may enter before A gets its turn.

*(Note: **deadlock-freedom** is closely related to progress; **starvation-freedom** requires bounded waiting.)*

### Peterson's algorithm (pure software for 2 threads)

Before jumping to hardware atomics, Gary Peterson (1981) showed mutual exclusion works in pure software under **sequential consistency** ([[ARC-08.02]]):

```pseudo
shared flag[2] = [false, false]
shared turn = 0

enter(i):                    // i is 0 or 1; j = 1 - i
    flag[i] = true           // I want to enter
    turn = j                 // politely yield priority to the other thread
    while flag[j] and turn == j:
        // busy-wait

exit(i):
    flag[i] = false
```

- **Mutual exclusion**: if both enter at once, both set `flag = true`, and whichever thread wrote `turn` **last** gets stuck spinning while the other enters!
- **Progress & bounded waiting**: if `j` isn't interested (`flag[j] == false`), `i` enters immediately; when `j` exits (`flag[j] = false`), `i` enters next.

> [!watch] Why Peterson's algorithm **fails** on modern CPUs without fences!
> Just like the store-buffer litmus test in [[ARC-08.02]], both x86-64 (TSO) and ARM/RISC-V (weak) can buffer the store `flag[i] = true` while hoisting the load `flag[j]` ahead of it! Both threads read `flag[other] == false` and **enter the critical section simultaneously**! Adding a full memory fence (`seq_cst`) fixes it, yet real systems just use hardware atomic RMW locks ([[OS-04.02]]).

### Common mistakes

> [!watch] Assuming "reading a single aligned `int` is safe without a lock"
> Data races are **undefined behaviour** in C/C++ (compilers can hoist reads out of loops or tear updates!). Even in memory-safe languages, stale CPU cache values or broken multi-variable invariants cause subtle bugs.

> [!watch] Using a plain `bool locked = false; while (locked); locked = true;`
> Checking `locked == false` and setting `locked = true` are **two separate steps**—both threads can pass the `while` simultaneously before either sets `locked = true`!

### Check yourself

<details class="answer">
<summary>What happens in Peterson's algorithm if Thread 0 removes the line `turn = 1`?</summary>

Thread 0 sets `flag[0] = true`, checks `flag[1]`. Wait—if Thread 1 sets `turn = 0`, Thread 1 yields to Thread 0; if both race, `turn` stays stuck at whatever old value it had! Mutual exclusion holds *only* if `turn` is written cleanly; removing it breaks **mutual exclusion** when `turn` initially favoured Thread 0 while Thread 1 enters via `flag[0]` check or vice versa (specifically, trace `flag[0]=T`, `flag[1]=T`, `turn=0`: Thread 0 enters immediately because `turn != 1`, Thread 1 spins—actually if Thread 1 writes `turn=0` *before* checking while `flag[0]=T`, mutual exclusion still needs both to yield; dropping `turn = j` on `0` lets Thread 0 barge past repeatedly, violating **bounded waiting** and if `turn` flips arbitrarily it risks breaking fairness/progress!).
</details>

<details class="answer">
<summary>Can a single-CPU machine still have race conditions?</summary>

**Yes!** Preemptive timer interrupts can context-switch Thread 1 out mid-critical-section and run Thread 2 on that exact same core—producing the identical lost update!
</details>
