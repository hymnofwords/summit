---
id: OS-04.03
title: "Semaphores and classic synchronisation patterns"
level: L3
hard: true
prereqs: ["OS-04.02"]
cues: ["semaphore", "Dijkstra", "P and V", "binary semaphore", "counting semaphore", "producer-consumer", "bounded buffer", "readers-writers", "reader writer lock", "dining philosophers"]
---

> [!story] The bouncer with a clicker counter
> A club allows 50 guests inside (**counting semaphore initialised to 50**). Every time someone walks in, the bouncer clicks down (`wait` / `P`). At zero, the 51st guest waits outside in line. Every time someone leaves, the bouncer clicks up (`signal` / `V`) and lets the next person in. Unlike a mutex, the person who *exits* doesn't have to be the same person who *entered*—what matters is the **count of permits**.

Invented by Edsger Dijkstra, a **semaphore** is an integer counter $S$ equipped with two atomic operations:

- **`wait(S)`** (historically **`P`**, Dutch *proberen* "to test"):
  - Decrements $S$ atomically. If $S$ becomes negative (or in the classic non-negative definition, if $S == 0$), the calling thread **blocks** until another thread signals.
- **`signal(S)`** (historically **`V`**, Dutch *verhogen* "to increment"):
  - Increments $S$ atomically. If threads are blocked waiting, wakes one up.

Two flavors:
- **Binary semaphore** (`S` starts at `1`): acts like a simple lock (though *without* owner checks—any thread may call `signal()`).
- **Counting semaphore** (`S` starts at `N`): manages a pool of `N` identical resources (e.g., database connections, empty buffer slots) or tracks **event ordering** (`S` starts at `0`!).

### Pattern 1: Signaling / Ordering (`S = 0`)

Make Thread B wait until Thread A finishes `init()`—even if B runs first!
```pseudo
shared done = Semaphore(0)

Thread A:
    init()
    signal(done)       // increments 0 -> 1 (or wakes B immediately)

Thread B:
    wait(done)         // blocks until A signals!
    use_initialized_data()
```
Notice how clean this is: **no race condition** regardless of whether A or B runs first!

### Pattern 2: Bounded-Buffer Producer–Consumer

Producers insert items into a circular buffer of capacity `MAX`; consumers remove them. We need **three** semaphores:
- `empty = Semaphore(MAX)` — counts free slots.
- `full = Semaphore(0)` — counts filled slots ready to consume.
- `mutex = Semaphore(1)` — protects the buffer pointers (`in`/`out` indices).

```pseudo
Producer:
    item = produce()
    wait(empty)            // 1. reserve a free slot FIRST!
    wait(mutex)            // 2. enter buffer critical section
    buf.push(item)
    signal(mutex)          // 3. leave critical section
    signal(full)           // 4. announce a new filled slot

Consumer:
    wait(full)             // 1. wait for an available item FIRST!
    wait(mutex)            // 2. enter buffer critical section
    item = buf.pop()
    signal(mutex)          // 3. leave critical section
    signal(empty)          // 4. announce a newly freed slot
    consume(item)
```

> [!watch] Swapping `wait(empty)` and `wait(mutex)` causes instant deadlock!
> If a Producer calls `wait(mutex)` **first**, discovers `empty == 0` (buffer full), and sleeps inside `wait(empty)` **while still holding `mutex`**: the Consumer tries `wait(mutex)` to remove an item and **blocks forever**! Always acquire counting/condition semaphores **before** `mutex`.

### Pattern 3: Readers–Writers lock (`rwlock`)

When data is read 99% of the time and written 1% of the time, allowing **many concurrent readers** while giving **writers exclusive access** dramatically boosts throughput!

- **Reader-preference (`rwlock`)**: first reader acquires `write_lock`; last reader releases `write_lock`.
  - *Risk*: continuous overlapping readers **starve writers indefinitely**!
- **Writer-preference / Fair queue (`rwlock`)**: once a writer arrives, a gate/turnstile semaphore blocks *new* readers behind the writer so existing readers drain and the writer runs next—eliminating starvation!

```pseudo
// Classic reader-preference readers-writers (watch writer starvation!)
shared rw_mutex = Semaphore(1)
shared count_mu = Semaphore(1)
shared readers  = 0

Reader:
    wait(count_mu)
    readers += 1
    if readers == 1:
        wait(rw_mutex)     // first reader locks out writers
    signal(count_mu)

    read_data()            // multiple readers allowed here simultaneously!

    wait(count_mu)
    readers -= 1
    if readers == 0:
        signal(rw_mutex)   // last reader unlocks writers
    signal(count_mu)

Writer:
    wait(rw_mutex)
    write_data()           // strictly exclusive!
    signal(rw_mutex)
```

### Common mistakes

> [!watch] Reading the semaphore's integer value to make branching decisions
> Checking `if (sem.value > 0) wait(sem)` is a classic **time-of-check-to-time-of-use (TOCTOU) race**—another thread can grab the last permit in between! Just call `wait(sem)` (or non-blocking `try_wait(sem)`).

> [!watch] Overusing raw semaphores for complex predicates
> Once state depends on multi-variable conditions ("withdraw only if `balance >= amt && !frozen`"), raw semaphores get error-prone fast—prefer **condition variables and monitors** ([[OS-04.04]]).

### Check yourself

<details class="answer">
<summary>What happens in Producer–Consumer if the buffer has `MAX = 1`, `empty = 1`, `full = 0`, and we accidentally initialise `mutex = 0`?</summary>

The very first thread to reach `wait(mutex)` blocks forever because nobody ever signals `mutex` first—instant deadlock!
</details>

<details class="answer">
<summary>In the reader-preference `rwlock` above, what protects the integer `readers` itself?</summary>

`count_mu`! Without `count_mu`, two readers calling `readers += 1` simultaneously could both miss `readers == 1` or lose a decrement so `rw_mutex` never gets released.
</details>
