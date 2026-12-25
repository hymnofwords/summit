---
id: OS-04.02
title: "Building locks: spinlocks, ticket locks and futexes"
level: L3
hard: true
prereqs: ["OS-04.01", "ARC-08.02 (forward)"]
cues: ["mutex", "spinlock", "test and set", "compare and swap", "ticket lock", "MCS lock", "futex", "two-phase lock", "disabling interrupts", "spin vs block"]
---

> [!story] Refreshing the website vs asking for a text message
> Suppose concert tickets go on sale in 2 seconds: hitting Refresh furiously (**spinlock**) wastes a little energy yet grabs the instant it opens. Suppose they go on sale in 2 days: hitting Refresh nonstop burns your laptop battery and accomplishes nothing—signing up for a **text alert (`futex`/blocking mutex)** lets you sleep peacefully and wake up the moment the lock is free!

How do operating systems and standard libraries actually build a fast, fair **mutex** from raw hardware instructions?

### Attempt 1: disabling interrupts (uniprocessor kernels only)

Inside a single-core kernel, executing `cli` (disable timer/hardware interrupts) prevents preemption during tiny critical sections.
- **Why it fails for user apps & multicore**:
  1. Untrusted user code must never disable interrupts (it could freeze the whole PC forever!).
  2. On **multicore CPUs**, disabling interrupts on Core 0 does **nothing** to stop Core 1 from entering the critical section at the same time!

### Attempt 2: Test-and-Set (`TAS`) spinlock

Using hardware atomic `TestAndSet(&lock, 1)` (sets `lock = 1` and returns the *old* value atomically, [[ARC-08.02]]):

```pseudo
lock(mu):
    while TestAndSet(&mu.flag, 1) == 1:
        // spin (busy-wait) until old value was 0!

unlock(mu):
    store_release(&mu.flag, 0)
```

- **Mutual exclusion**: guaranteed!
- **Fairness (bounded waiting)**: **NO**—a lucky core arriving late can steal the lock repeatedly, starving others!
- **Cache-line storm**: every spinning core hammers `TestAndSet` (a **write**!), forcing MESI invalidations ([[ARC-08.01]]) across the entire chip!
- *Simple improvement — **Test-and-Test-and-Set (TTAS)***: read `while (mu.flag == 1);` first in shared (`S`) cache state, attempting the atomic write only when `flag` drops to `0` (plus `pause` hint on x86).

### Attempt 3: Ticket lock (fair FIFO spinlock)

Using atomic **Fetch-and-Add (`FAA`)**—just like taking a paper number at a bakery!

```pseudo
lock(mu):
    my_ticket = FetchAndAdd(&mu.next_ticket, 1)
    while load_acquire(&mu.now_serving) != my_ticket:
        pause()

unlock(mu):
    store_release(&mu.now_serving, mu.now_serving + 1)
```

**Guaranteed FIFO fairness (bounded waiting)**! Every waiter enters in exact arrival order. *(At very high core counts, 64+ cores spinning on `now_serving` still create a thundering-herd cache invalidation when `unlock` increments it; **MCS locks** solve even that by giving each waiter its own private local spin flag inside a linked queue!)*

### Spinning vs blocking: the two-phase `futex`

Spinning wastes 100% of a CPU core if the lock holder was preempted or takes milliseconds to finish. Blocking (putting the thread into the kernel's `BLOCKED` wait queue) saves CPU, yet costs a ~1–5 µs syscall/context switch.

Modern Linux **`pthread_mutex_t`** (and Rust/Go/Windows locks) use a **futex (Fast Userspace Mutex)**:
1. **Uncontended fast path (zero syscalls!)**: try a single user-space atomic `CAS(&state, UNLOCKED, LOCKED)`. Success takes **~10 nanoseconds** and never enters the kernel!
2. **Contended adaptive spin (optional)**: spin briefly (a few dozen–hundred iterations) in case the holder on another core releases in nanoseconds.
3. **Sleep fallback**: if still held, call `futex_wait(&state, ...)` to park the thread cleanly inside the kernel wait queue. On `unlock()`, if waiters exist, the owner calls `futex_wake()` to wake one waiter.

### Spinlock vs Mutex decision table

| Criterion | Spinlock | Blocking Mutex (`futex`) |
|---|---|---|
| Wait mechanism | Busy-wait (burns CPU) | Sleeps in kernel (yields CPU) |
| Uncontended acquire | ~5–15 ns | ~10–25 ns (futex fast path) |
| Best critical-section length | Very short (< ~1 µs, no I/O) | Medium to long, or uncertain |
| Safe inside hard ISR? | **Yes** (kernel `spin_lock_irqsave`) | **Never!** (cannot sleep in ISR) |
| Safe when holding thread is preempted? | **Wastes whole quantum!** | **Yes** |

### Common mistakes

> [!watch] Using a spinlock in user space while competing on oversubscribed cores
> If Thread A holds the spinlock and gets preempted by the OS scheduler, Thread B spins pointlessly for its *entire* 10 ms time slice waiting for A—which can't even run until B stops spinning!

> [!watch] Unlocking a mutex from a different thread than the locker
> Mutexes enforce **ownership**: only the acquiring thread should unlock it (otherwise use a **semaphore** or **condition variable**).

### Check yourself

<details class="answer">
<summary>Compare cache coherence traffic of naive `TAS` spinlock vs `TTAS` when 8 cores wait for a held lock.</summary>

Naive `TAS` issues continuous atomic **writes** on all 8 cores, ping-ponging the lock cache line in `M` state nonstop across the interconnect. `TTAS` lets all 7 waiting cores read happily in local **`S` (Shared)** cache state until the holder actually writes `0`!
</details>

<details class="answer">
<summary>Why is Linux's `futex` so fast when 99% of lock acquisitions have zero contention?</summary>

On the uncontended fast path, locking and unlocking happen **100% in user space** with a single atomic instruction—making **zero kernel syscalls**!
</details>
