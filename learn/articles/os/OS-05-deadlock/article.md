## The 60-second version

A **deadlock** is a permanent traffic gridlock where every thread in a set holds a resource another thread needs and refuses to let go—so **nobody ever moves again**.

- **All four Coffman conditions must hold simultaneously**: **mutual exclusion**, **hold-and-wait**, **no preemption**, and **circular wait** ([[OS-05.01]]).
- **Resource-Allocation Graphs (RAG)**: for single-instance resources, **cycle $\iff$ deadlock**; for multi-instance resources, a cycle is **necessary, not sufficient** ([[OS-05.01]]).
- **Prevention breaks one condition**—by far the most practical engineering fix is breaking **circular wait** with a **strict global lock order** (always lock lower ID / address before higher) ([[OS-05.02]]).
- **Avoidance (Banker's algorithm)** checks before granting a request whether at least one **safe completion sequence** still exists (`Need <= Work`). Powerful in theory, rarely used in general OSes because apps can't declare max needs upfront ([[OS-05.03]]).
- **Detection & recovery**: databases and kernels run cycle detection on **wait-for graphs**, abort/roll back a victim transaction, or debug with Linux `lockdep` and thread dumps ([[OS-05.04]]).

## Use this when

**A multi-lock service or database freezes at 0% CPU while remaining alive.** Grab a stack/thread dump and trace which thread holds Lock A while waiting on Lock B ([[OS-05.01]], [[OS-05.04]]).

**You are writing `transfer(from_account, to_account, amount)`.** Lock `min(from, to)` first, then `max(from, to)`—otherwise `transfer(A, B)` and `transfer(B, A)` deadlock instantly! ([[OS-05.02]]).

**You need to solve a Banker's algorithm problem or design a cycle detector.** Follow `Need = Max - Allocation` step by step and mark finished processes cleanly ([[OS-05.03]], [[OS-05.04]]).

**Not this topic:** race conditions and mutex implementations live in [[OS-04]]; database 2PL deadlock handling also appears in [[DB-06]].

### Two keys and no progress

Mira holds the studio key and waits for the equipment key. Jo holds the equipment key and waits for the studio key. Giving either person more time changes nothing. What rule could have prevented this?

Require everyone who needs both keys to collect the studio key first. Whoever loses that race waits empty-handed, leaving the equipment key available to the winner. A consistent order works because a chain of requests can only move forward through the order. It cannot circle back.

## When you're stuck on a problem like this

1. **Check single-instance vs multi-instance resources before declaring deadlock from a RAG cycle.** One extra spare instance held by a finishing process can dissolve a cycle! ([[OS-05.01]]).
2. **Distinguish deadlock, livelock, and starvation.** Deadlock = 0% CPU, permanently stuck. Livelock = 100% CPU, threads keep retrying and politely backing off in sync! Starvation = unfairness, others keep progressing ([[OS-05.01]]).
3. **In Banker's algorithm, remember `Request` must pass *two* checks** (`Request <= Need` AND `Request <= Available`) *before* running the safety test on the hypothetical post-grant state ([[OS-05.03]]).
4. **Watch hidden lock cycles through callbacks and object references!** Even with ordered `lock(L1); lock(L2)`, calling user callbacks while holding `L1` lets the callback silently acquire `L0` ([[OS-05.02]]).

### Three small cases

**`transfer(A, B)` and `transfer(B, A)` hang in production.** Classic AB-BA lock inversion. Fix: order locks by canonical unique ID (handle `A == B` self-transfer first so you don't self-deadlock on a non-reentrant mutex!).

**Two threads using `try_lock()` spin at 100% CPU forever releasing and retrying.** Classic **livelock**. Fix: add **randomised exponential backoff** so they fall out of sync.

**A single thread locks a non-reentrant mutex twice inside recursive helper calls.** Self-deadlock (cycle of length 1!). Separate public locked entry points from private `_unlocked` helpers.

### Which lesson to open

- AB-BA trace, deadlock vs livelock vs starvation, 4 Coffman conditions, RAG: [[OS-05.01]].
- Prevention strategies (lock ordering, try-lock backoff, all-or-nothing): [[OS-05.02]].
- Safe/unsafe states and Banker's algorithm worked trace: [[OS-05.03]].
- Wait-for graphs, detection, recovery, ostrich algorithm, `lockdep`: [[OS-05.04]].

## Cheat card

| Strategy | Core Idea | Practical Use |
|---|---|---|
| **Prevention** | Break ≥1 Coffman condition (usually **circular wait** via lock order) | **#1 choice in OS & app code** |
| **Avoidance (Banker's)** | Refuse requests leading to an **unsafe** state | Textbooks, rare fixed-resource systems |
| **Detection + Recovery** | Find cycles in wait-for graph; abort/rollback victim | **Databases (PostgreSQL, MySQL)** |
| **Ostrich algorithm** | Ignore extremely rare deadlocks; reboot/restart if hit | Edge-case hardware/desktop OSes |

**Four Coffman conditions (ALL required):** Mutual Exclusion · Hold and Wait · No Preemption · Circular Wait.

**One sentence:** Break one of the four Coffman conditions—almost always circular wait via strict lock ordering—and deadlock becomes mathematically impossible.
