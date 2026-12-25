---
id: PL-07.02
title: "CSP and message-passing channels"
level: L3
hard: false
prereqs: ["PL-07.01"]
cues: ["CSP", "Communicating Sequential Processes", "channels", "Go goroutines", "M:N scheduler", "work stealing", "select statement", "buffered channel", "unbuffered channel", "fan-in fan-out", "goroutine leak"]
---

> [!story] Passing clipboards across a counter
> Instead of letting five kitchen cooks reach into the same spice jar simultaneously (locking it every second), give each cook a private station and connect them with pass-through windows. When Cook A finishes chopping carrots, she drops the bowl in the window and forgets about it; Cook B picks it up and owns it completely. Two cooks never touch the same bowl at the same instant.

Tony Hoare introduced **Communicating Sequential Processes (CSP)** in 1978, famously inspiring Go's concurrency proverb: *"Do not communicate by sharing memory; instead, share memory by communicating."*

### Anonymous processes and typed channels

CSP has two core primitives:
1. **Lightweight sequential processes** (goroutines in Go, `core.async` go-blocks in Clojure, tasks in OCaml 5).
2. **Typed channels** connecting them—first-class conduits rather than named destination actors! (That is the key difference from the Actor model in [[PL-07.03]]: processes do not know *who* is on the other end of a channel, only the channel itself.)

| Channel type | Send behaviour | Receive behaviour | Synchronisation |
|---|---|---|---|
| **Unbuffered** (`cap = 0`) | Blocks until a receiver is ready (rendezvous) | Blocks until a sender is ready | Strong happens-before handshake |
| **Buffered** (`cap = k`) | Succeeds immediately until `len == k`, then blocks | Blocks when empty | Decouples bursty producer/consumer rates |

### Multiplexing with `select` and pipelines

The **`select`** statement waits simultaneously on *multiple* channel operations and runs whichever becomes ready first (picking uniformly at random if multiple are ready, to avoid starvation). That enables clean timeouts, cancellation, and **fan-out / fan-in** pipelines:

```pseudo
// Worker pool with cancellation (prevents leaked workers on timeout!)
fun worker(ctxDone, jobs, results):
    loop:
        select:
            case <-ctxDone:
                return
            case job, ok <- jobs:
                if not ok: return
                res = process(job)
                select:
                    case results <- res:
                    case <-ctxDone:
                        return
```

### How Go runs millions of goroutines: the M:N work-stealing scheduler

An OS thread carries ~1–8 MB of stack and requires kernel context switches (~1–5 µs). Go multiplexes $M$ goroutines (starting at a **2 KB** growable stack) onto $N$ logical processors (`P`, defaulting to CPU cores) backed by OS threads (`M`):
- Each `P` maintains a local FIFO run queue of runnable goroutines (minimal lock contention).
- When a `P` runs out of work, it **steals half** the run queue from a busy peer `P` (**work-stealing scheduler**).
- When a goroutine blocks on network I/O, the runtime parks it in the OS poller (`epoll`/`kqueue`) and immediately runs another goroutine on the same OS thread; when a goroutine blocks on a channel, it parks in the channel's wait queue at ~tens of nanoseconds cost.

> [!watch] Watch out: channel leaks and deadlocks
> Channels do *not* eliminate deadlocks or leaks automatically! If a worker tries to send to an unbuffered channel after the caller timed out and stopped reading, that goroutine stays parked **forever**—retaining its stack and referenced memory. Always pair channel sends/receives with a cancellation channel (`ctx.Done()`) or ensure senders close channels only after finishing.

> [!pause] Pause and check
> Why does an **unbuffered** channel send/receive pair act as both a data transfer *and* a synchronisation barrier?

<details class="answer">
<summary>Answer</summary>

An unbuffered channel has capacity zero, so neither side can proceed until both sender and receiver meet at the rendezvous point. Thus the send operation strictly synchronises-with (happens-before) the completion of the corresponding receive.
</details>
