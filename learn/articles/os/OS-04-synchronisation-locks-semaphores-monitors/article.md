## The 60-second version

When multiple threads share memory, the scheduler can interrupt any thread between *any* two machine instructions. **Synchronisation primitives** make multi-step updates behave as safe, indivisible transactions.

- **Critical section rules**: any valid mutual-exclusion protocol must guarantee **mutual exclusion** (at most one thread inside), **progress** (no pointless stalling when nobody is inside), and **bounded waiting** (no starvation) ([[OS-04.01]]).
- **Locks** rely on atomic hardware RMW (`TAS`, `CAS`, `LL/SC`, `FAA`). **Spinlocks** busy-wait (great for nanosecond kernel sections); **ticket locks** add FIFO fairness; **futexes** spin briefly then sleep in the kernel when contended ([[OS-04.02]]).
- **Semaphores** wrap an integer counter with atomic `wait()` (`P`, decrement/block at 0) and `signal()` (`V`, increment/wake). Ordering `empty`/`full` **before** `mutex` in producer-consumer prevents deadlock! ([[OS-04.03]]).
- **Condition variables & monitors**: pair a `condvar` with a `mutex` and **always check the predicate inside a `while` loop** (Mesa semantics + spurious wakeups!) ([[OS-04.04]]).
- **Real-world traps**: **priority inversion** (solved by priority inheritance), **atomicity/order violations**, coarse vs fine locking, and the lock-free **ABA problem** ([[OS-04.05]]).

## Use this when

**A multithreaded counter or data structure occasionally drops updates or corrupts itself.** Protect the full read-modify-write invariant with a lock or atomic ([[OS-04.01]], [[OS-04.02]]).

**Threads hang forever waiting on a queue or flag.** Check semaphore acquisition order (`wait(empty)` before `wait(mutex)`), or check for a **lost wakeup** where `signal()` ran before `wait()` updated the predicate under the lock ([[OS-04.03]], [[OS-04.04]]).

**A high-priority real-time task freezes behind a low-priority task.** Diagnose **priority inversion** and enable priority inheritance ([[OS-04.05]]).

**Not this topic:** circular lock cycles and Banker's algorithm live in [[OS-05]]; hardware memory fences live in [[ARC-08.02]].

### The last seat

Two people see one seat left. Each checks availability, receives a yes and books. Even if each update writes zero correctly, two people now have tickets. Where should a lock begin?

Take it before checking the seat and hold it until the reservation is recorded. The second person then checks after the first update and sees zero. Locking only the final write leaves both earlier decisions intact. The whole decision depends on a fact that must stay true until you act.

## When you're stuck on a problem like this

1. **Always check `if` vs `while` around `cond.wait()`.** If you wrote `if`, change it to `while` immediately ([[OS-04.04]]).
2. **Verify you update shared state *under the same mutex* before calling `signal()`.** Otherwise a waiter can check the condition, see `false`, get preempted, miss the signal, and sleep forever (**lost wakeup**) ([[OS-04.04]]).
3. **Check lock acquisition order in producer-consumer.** Holding `mutex` while blocking on `wait(empty)` deadlocks the consumer that needs `mutex` to drain the buffer! ([[OS-04.03]]).
4. **Never spin-wait on a single-core CPU with a non-preemptive lock**—and avoid spinlocks when holding a lock across I/O or sleep ([[OS-04.02]]).

### Three small cases

**`counter++` run 1,000,000 times on two threads prints `1,342,819` instead of `2,000,000`.** `counter++` compiles to three instructions (`load`, `add`, `store`). Both threads loaded the same value and overwrote each other's result (**lost update**).

**Two producers and one consumer deadlock on a bounded buffer.** Producer acquired `mutex` first, then saw buffer full and slept on `empty`. Consumer tried to acquire `mutex` to empty a slot and blocked forever.

**A lock-free stack pops a recycled node and corrupts its `next` pointer.** Classic **ABA problem**: node `A` was popped, freed, reallocated, and pushed back onto the head while Thread 1 paused—fooling `CAS(&head, A, B)` into thinking nothing changed.

### Which lesson to open

- Race conditions, lost updates, critical-section rules, Peterson's algorithm: [[OS-04.01]].
- Building locks: TAS, CAS, ticket locks, spinning vs blocking, futexes: [[OS-04.02]].
- Semaphores, signaling, producer-consumer, readers-writers: [[OS-04.03]].
- Condition variables, Mesa vs Hoare semantics, monitors: [[OS-04.04]].
- Priority inversion, granularity, concurrency bugs, lock-free & ABA: [[OS-04.05]].

## Cheat card

| Primitive | Core Operations | Key Rule / Use |
|---|---|---|
| **Mutex / Lock** | `lock()`, `unlock()` | Only the owning thread unlocks; protects mutual exclusion |
| **Spinlock** | Atomic RMW loop | Short critical sections on multicore; never sleep while holding |
| **Futex** | Fast user-space atomic; kernel sleep on contention | Basis of Linux `pthread_mutex_t` |
| **Semaphore** | `P`/`wait` (dec, block if `<0`/0), `V`/`signal` (inc, wake) | Counting resource slots or thread ordering; no ownership rule |
| **Condition variable** | `wait(cv, mu)`, `signal(cv)`, `broadcast(cv)` | **Always** hold `mu` and loop with `while (!cond)` |
| **Monitor** | Object pairing lock + condvars + private state | Encapsulates thread safety behind methods |

**One sentence:** Share as little mutable state as possible; when you must share it, enforce invariants with the simplest lock or monitor before ever reaching for lock-free cleverness.
