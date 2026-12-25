## The 60-second version

Concurrency is *structuring* a program around independently progressing tasks; parallelism is *executing* multiple tasks simultaneously on multiple CPU cores. Different concurrency models trade raw hardware control against bug resistance.

- **Shared memory + locks** is fast and universal, yet prone to **data races**, **deadlocks**, and non-composable locks; correctness requires a strict **happens-before** ordering ([[PL-07.01]]).
- **CSP (Communicating Sequential Processes)** connects lightweight green threads (e.g. Go goroutines on an M:N scheduler) via typed **channels** and `select`—*"share memory by communicating"* ([[PL-07.02]]).
- The **Actor model** isolates mutable state inside independent actors with asynchronous **mailboxes**, scaling seamlessly across machines with **supervision trees** ("let it crash") ([[PL-07.03]]).
- **STM** brings composable optimistic transactions (`retry`/`orElse`) to shared memory; **async/await** compiles I/O-bound suspension points into non-blocking event-loop **state machines** ([[PL-07.04]]).

## Use this when

**A multi-threaded counter loses updates or prints stale flags.** Two threads touch shared memory without a happens-before edge (mutex or atomic acquire/release) ([[PL-07.01]]).

**Composing two lock-protected operations risks deadlock.** Acquire locks in a strict global order, switch to channel ownership transfer, or use STM ([[PL-07.01]], [[PL-07.04]]).

**You need to multiplex 100,000 idle network sockets on a few CPU cores.** Use async/await event loops or an M:N goroutine/actor runtime instead of 100k OS threads ([[PL-07.02]], [[PL-07.04]]).

**One failing worker must not bring down the entire service.** Isolate workers as supervised actors that restart cleanly from known-good state ([[PL-07.03]]).

**Not this topic:** OS threads, context switches and scheduling hardware are in [[OS-01]]; Rust's affine borrow checker is in [[PL-02.05]].

### Who owns the counter?

Two workers finish tasks and both want to update a total. One design gives them a shared counter protected by a lock. Another gives a single worker the counter and sends it completion messages.

In the first design, look for every place that touches the counter and check the locking rule. In the second, the owner handles one message at a time. The question shifts to delivery. If one completion arrives twice, how will the owner recognise it? Ownership simplifies one problem while leaving another to solve.

## When you're stuck on a problem like this

1. **Check the four Coffman conditions for deadlock.** Mutual exclusion, hold-and-wait, no preemption, circular wait—breaking *any one* prevents deadlock ([[PL-07.01]]).
2. **Distinguish data race from logical race condition.** A mutex stops data races on `balance`, yet `if check() { withdraw() }` can still double-spend unless wrapped together ([[PL-07.01]]).
3. **Hunt for blocked senders with no receiver.** Unclosed/unbuffered channels leak goroutines forever ([[PL-07.02]]).
4. **Add bounded mailboxes / backpressure.** Unbounded queues turn slow consumers into out-of-memory crashes ([[PL-07.03]]).
5. **Never block the event loop thread.** Synchronous disk/CPU work inside an `async` handler starves every other awaiting task ([[PL-07.04]]).

### Three small cases

**A Java/C++ flag `ready = true` set on Thread A is never seen by Thread B spinning in `while (!ready) {}`.** Without `volatile`/atomic acquire-release, the compiler legally hoists the read out of the loop ([[PL-07.01]]).

**A Go worker pool leaks 10,000 goroutines after HTTP timeouts.** Workers try to send results into an unbuffered channel whose caller already returned on timeout; pass a `context.Done()` branch into `select` ([[PL-07.02]]).

**A Node.js/Python `async` server stalls for 3 seconds on every request.** One endpoint runs heavy JSON/crypto CPU work directly on the single event-loop thread instead of offloading to a thread pool ([[PL-07.04]]).

## Cheat card

| Model | Shared state? | Communication | Composable? | Best suited for |
|---|---|---|---|---|
| Locks & atomics | Yes | Mutex / CAS / memory fences | No (deadlock risk) | Low-level kernels, tight shared data |
| CSP / channels | Optional (discouraged) | Sync/buffered typed channels | Via `select` | Pipelines, Go-style network services |
| Actors | No (isolated) | Async mailboxes + location transparency | Message protocols | Fault-tolerant distributed systems |
| STM | Yes (TVars) | Optimistic atomic blocks + `retry` | Yes! | Complex in-memory multi-object invariants |
| Async / await | Shared or single-threaded | Futures / event loop state machines | Yes (`join`, `race`) | Massive I/O concurrency (web/RPC) |

**The one sentence.** Concurrency bugs vanish fastest when you minimise shared mutable state—passing ownership through channels, isolating it inside actors, or guarding it with composable transactions.
