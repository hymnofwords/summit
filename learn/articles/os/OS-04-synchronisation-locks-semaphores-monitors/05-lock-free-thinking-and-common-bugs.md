---
id: OS-04.05
title: "Priority inversion, lock granularity and lock-free ABA"
level: L4
hard: true
prereqs: ["OS-04.04"]
cues: ["priority inversion", "priority inheritance", "Mars Pathfinder", "lock granularity", "coarse vs fine locking", "lock striping", "atomicity violation", "order violation", "lock-free", "ABA problem", "RCU"]
---

> [!story] The Mars Pathfinder bug (1997)
> Every few minutes on Mars, the Pathfinder rover kept mysteriously rebooting! Engineers traced the culprit to **priority inversion**: a **low-priority** weather task acquired a shared bus lock, got preempted by a **medium-priority** communications task that didn't even need the lock, and starved the **high-priority** bus-manager task waiting on that lock! When the watchdog timer saw the high-priority task hadn't checked in, it reset the entire spacecraft. Enabling **priority inheritance** patched it remotely from Earth!

Writing correct concurrent software takes more than knowing how `mutex.lock()` works—real bugs hide in **scheduling interactions**, **granularity trade-offs**, and **lock-free subtleties**.

### Priority inversion and priority inheritance

```text
  Priority HIGH   :              [wants lock L -> BLOCKED!] ---------------------> [watchdog fires!]
  Priority MEDIUM :     [runs CPU burst endlessly, preempting LOW!]
  Priority LOW    : [holds lock L] ------------------------------------------> (never finishes to unlock!)
```

Notice the absurdity: Medium doesn't even touch lock `L`, yet it effectively **preempts High** indirectly (**unbounded priority inversion**)!

**Fixes**:
- **Priority inheritance** (supported in `pthread` mutexes via `PTHREAD_PRIO_INHERIT` and Linux `rt_mutex`): while High blocks waiting for Low's lock, the kernel temporarily **boosts Low's priority to High** so Medium can't preempt it! Low quickly finishes, releases `L`, drops back to Low, and High runs!
- **Priority ceiling protocol**: assigns each lock the highest priority of any task that *might* acquire it, preventing both priority inversion and deadlock.

### Lock granularity: coarse vs fine vs striping

| Strategy | Example | Pros | Cons |
|---|---|---|---|
| **Coarse-grained** | One global lock protecting the whole hash table | Dead-simple, zero deadlock risk | Zero parallel scaling under contention |
| **Fine-grained** | One lock per bucket or per tree node (**hand-over-hand locking**) | High concurrency | Higher memory overhead, complex **lock ordering** (deadlock risk!) |
| **Lock striping** | Fixed array of 64 locks; bucket `k` uses `locks[k % 64]` | Bounded memory, near-fine scaling | Slight rare collision between unrelated buckets |
| **Read-Copy-Update (RCU)** | Linux kernel: readers run **lock-free**; writers clone + atomic swap + free after grace period | Blazing read-mostly scaling (zero cache bounces for readers!) | Complex reclamation; extra memory for writers |

### Taxonomy of non-deadlock concurrency bugs

Studies of real-world bugs (Lu et al.) found most non-deadlock bugs fall into two simple shapes:
1. **Atomicity violation**: programmer assumed two separate reads/writes execute atomically together, yet another thread interleaved in between (e.g., `if (obj != null) obj.use()` while Thread 2 sets `obj = null`!).
   - *Fix*: wrap the entire check-and-use inside **one** lock scope.
2. **Order violation**: Thread A expects Thread B to have already initialised `state` before A reads it, yet forgot a barrier/semaphore/join (e.g., spawning a worker before assigning `global_ptr`).
   - *Fix*: coordinate with a condition variable, semaphore (`S=0`), or `join()`.

### Lock-free programming and the ABA problem

A data structure is **lock-free** if *some* thread is guaranteed to make progress in a finite number of steps (usually built with **CAS retry loops**, [[ARC-08.02]]):

```pseudo
// Lock-free Treiber stack pop (HAS A SUBTLE ABA BUG!)
pop():
    loop:
        old_head = head
        if old_head == NULL: return NULL
        next_node = old_head.next
        if CAS(&head, old_head, next_node):   // looks unchanged!
            return old_head
```

**The ABA trace**:
1. Stack is `A -> B -> C`. Thread 1 reads `old_head = A`, `next_node = B`, then **gets preempted** right before `CAS`!
2. Thread 2 pops `A`, pops `B`, **frees `B`**, **reallocates a brand-new object at address `A`**, pushes `A -> C` onto the stack!
3. Thread 1 wakes up and runs `CAS(&head, A, B)`: `head` is **still `A`**, so `CAS` **succeeds**—and sets `head` to the **dangling/freed pointer `B`**, corrupting the entire stack!

**Standard fixes for ABA**:
- **Tagged (versioned) pointers**: store `(pointer, counter)` together (e.g., 128-bit `CAS` or unused upper bits on 48-bit x86-64 pointers). Every push increments the counter: `(A, 0) != (A, 2)`!
- **Safe memory reclamation**: **hazard pointers**, **epoch-based reclamation**, or **garbage collection** (Java/Go/C# prevent use-after-free, though logical ABA can still happen if nodes are pooled!).

### Common mistakes

> [!watch] Jumping straight to lock-free `CAS` loops for speed
> Under high contention, failed `CAS` retries bounce cache lines just like spinlocks—often **slower** than a well-designed sharded mutex or channel! Always benchmark first.

> [!watch] Releasing a lock between checking a condition and acting on it
> Splitting `lock(); ok = is_empty(); unlock(); if (ok) { lock(); pop(); unlock(); }` introduces a classic TOCTOU atomicity violation!

### Check yourself

<details class="answer">
<summary>In the priority inversion scenario, why does Medium starve High even though Medium never touches lock `L`?</summary>

Medium has higher priority than Low, so Medium keeps preempting Low and preventing Low from completing its critical section and unlocking `L`. Because High is blocked on `L`, High is stuck waiting indirectly for Medium!
</details>

<details class="answer">
<summary>How does a version tag stop the ABA bug in the lock-free stack?</summary>

Even if the allocator reuses the exact same memory address `A`, the monotonic version counter changed (`A#1` → `A#3`), so `CAS(&head, (A, 1), (B, 2))` **detects the mismatch and fails cleanly**, retrying with the fresh head!
</details>
