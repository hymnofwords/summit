---
id: OS-05.02
title: "Prevention: breaking the four Coffman conditions"
level: L3
hard: false
prereqs: ["OS-05.01"]
cues: ["deadlock prevention", "lock ordering", "canonical lock order", "try-lock", "exponential backoff", "all-or-nothing locking", "preemption", "lock hierarchy"]
---

> [!story] Numbering every fork at the table
> Five philosophers sit around a table with forks numbered `1, 2, 3, 4, 5`. Introduce **one tiny rule**: *"Always pick up your **lower-numbered** fork first."* Philosophers 1–4 pick up forks `1, 2, 3, 4`. Philosopher 5 sits between `5` and `1`—her **lower** fork is `1`, which is already held! She waits empty-handed, leaving fork `5` free for Philosopher 4 to eat, put both forks down, and let everyone finish cleanly!

Because deadlock requires **all four** Coffman conditions ([[OS-05.01]]), breaking **even one** guarantees deadlock can never happen. Each condition suggests a different engineering technique.

### 1. Break **Circular Wait** — Strict Lock Ordering *(the gold standard!)*

Assign every lock a **total order** (e.g., layer hierarchy number, account ID, or memory address of the lock struct). Rule: **never acquire a lower-ranked lock while holding a higher-ranked lock!**

```pseudo
transfer(acc_from, acc_to, amount):
    if acc_from.id == acc_to.id: return      // guard self-transfer!
    first, second = sorted([acc_from, acc_to], by=id)
    lock(first.mu)
    lock(second.mu)
    acc_from.balance -= amount
    acc_to.balance   += amount
    unlock(second.mu)
    unlock(first.mu)
```

*Proof*: suppose a cycle existed: $L_1 \to L_2 \to \dots \to L_k \to L_1$. Following edges implies $\text{rank}(L_1) < \text{rank}(L_2) < \dots < \text{rank}(L_k) < \text{rank}(L_1)$—a mathematical contradiction!

- **Real-world note**: in huge systems like the Linux kernel or databases, write down a documented **lock hierarchy** (e.g., `page_lock -> inode_lock -> dentry_lock`) and enforce it automatically in debug builds using **`lockdep`**!
- **Pointer-address trick**: when two objects have no natural ID, compare their lock memory addresses (`uintptr_t(&a.mu) < uintptr_t(&b.mu)`).

### 2. Break **No Preemption** — `try_lock()` + Release & Backoff

If acquiring the second lock fails immediately with non-blocking `try_lock()`, **voluntarily release the first lock** and retry:

```pseudo
loop:
    lock(A)
    if try_lock(B):
        break              // got both!
    unlock(A)              // back out to break hold-and-wait/no-preemption
    sleep_random_backoff() // jitter prevents livelock!
```

*Watch out*: without **randomised backoff**, two threads can dance in perfect lockstep (grab `A`/grab `B`, both fail `try_lock`, both release, repeat forever)—turning deadlock into **livelock**!

### 3. Break **Hold and Wait** — All-or-Nothing Acquisition

Wrap acquiring all needed locks inside a single global **meta-lock** (`lock(meta); lock(A); lock(B); unlock(meta);`), or require a process to request **all** resources up front before starting.
- *Downsides*: reduces concurrency (meta-lock bottleneck), hurts utilisation (holding resources you won't need until the end), and requires knowing every needed resource in advance (hard with dynamic hash maps or callbacks!).

### 4. Break **Mutual Exclusion** — Lock-Free / Immutable / Copy-on-Write

Wait-free/lock-free atomics (`CAS`, `fetch_add`, [[OS-04.05]]), immutable data structures, or **message passing / actor queues** eliminate blocking locks entirely! (Yet you can't share a single physical hardware printer without mutual exclusion.)

### Comparison of prevention techniques

| Condition Broken | Technique | Real-World Practicality |
|---|---|---|
| **Circular wait** | Total lock ordering | **Excellent** (default best practice!) |
| **No preemption** | `try_lock()` + random backoff | **Good** for rare dynamic pairs (watch livelock) |
| **Hold and wait** | Global meta-lock / upfront request | Poor concurrency; useful only when rare/small |
| **Mutual exclusion** | Immutable data / lock-free atomics / channels | **Excellent** where applicable (counters, pipelines) |

### Common mistakes

> [!watch] Ordering by lock *address* when forgetting self-transfer (`A == B`)
> If `acc_from == acc_to`, both `first` and `second` point to the same lock—locking it twice self-deadlocks on a non-reentrant mutex! Always check `if (a == b)` first.

> [!watch] Invoking unknown callbacks while holding an internal lock
> Calling `user_callback()` under `mu` opens the door for **lock inversion** because the callback might acquire another lock that another thread holds while calling back into your module! Copy state, **unlock**, *then* invoke callbacks.

### Check yourself

<details class="answer">
<summary>In the Dining Philosophers solution with numbered forks `1..5`, does picking up the lower fork first also guarantee zero starvation?</summary>

It strictly guarantees **zero deadlock**. Starvation freedom depends on the underlying mutex fairness (e.g., FIFO ticket locks / fair mutexes prevent two fast neighbours from starving a slow philosopher between them).
</details>

<details class="answer">
<summary>Why is releasing Lock A when `try_lock(B)` fails dangerous without a random delay?</summary>

Both threads can repeatedly grab their first lock, fail `try_lock`, release simultaneously, and repeat indefinitely—consuming 100% CPU in **livelock**.
</details>
