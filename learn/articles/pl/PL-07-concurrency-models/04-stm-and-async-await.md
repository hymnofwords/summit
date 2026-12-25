---
id: PL-07.04
title: "STM and async/await state machines"
level: L4
hard: true
prereqs: ["PL-05.04", "PL-07.01"]
cues: ["software transactional memory", "STM", "optimistic concurrency", "TVar", "retry", "orElse", "composable transactions", "async await", "event loop", "future", "promise", "state machine transformation", "function coloring"]
---

> [!story] Drafting on scratch paper, and pausing at a traffic light
> Two very different ideas finish our tour of concurrency. **STM** lets threads edit shared variables on scratch paper first, then atomically publish the edits only if nobody else touched the same rows meanwhile—making multi-object updates compose cleanly with zero deadlocks. **Async/await** solves a different problem: instead of burning an entire OS thread just to wait for a network packet, the compiler chops your function at every `await` into a resumable state machine parked on a lightweight event loop.

### Software Transactional Memory (STM)

Borrowed from database ACID transactions (without Durability—just **Atomicity, Consistency, Isolation** in RAM), **STM** (Shavit & Touitou, 1995; famed in Haskell `Control.Concurrent.STM` and Clojure `dosync`/`ref`) wraps reads and writes to **transactional variables (`TVar`s)** inside an `atomic { ... }` block:

```pseudo
// Composable! Two independent atomic operations combine into one atomic transfer
fun withdraw(acct, amt):
    bal = readTVar(acct)
    if bal < amt: retry          // suspend cleanly until `acct` changes!
    writeTVar(acct, bal - amt)

fun transfer(from, to, amt):
    atomic:
        withdraw(from, amt)
        deposit(to, amt)
```

How STM works underneath (**optimistic concurrency control**):
1. While executing `atomic`, every `readTVar` records `(var, version_seen)` in a thread-local **read log**, and every `writeTVar` buffers `(var, new_value)` in a thread-local **write log** (nothing touches shared memory yet!).
2. At commit time, the runtime briefly locks/validates that every `TVar` in the read log still holds its recorded version.
3. If valid → publish all buffered writes atomically and increment versions.
4. If any `TVar` changed (**conflict**) → discard the logs and transparently **retry** the transaction!

**Why STM is uniquely composable:** locks cannot be glued together safely (calling `transfer(A, B)` and `transfer(B, A)` deadlocks), whereas composing two STM actions inside one `atomic` block is **deadlock-free** and atomic automatically! Even better, `retry` blocks cleanly until some `TVar` read during the attempt actually changes (no busy-waiting!), and `orElse(tx1, tx2)` runs `tx2` if `tx1` calls `retry`.

> [!watch] Watch out: why STM forbids arbitrary I/O
> Because a conflicting transaction can abort and re-run multiple times, executing `chargeCreditCard()` or `print()` inside an `atomic` block would fire **multiple times**! Haskell enforces purity at the type level (the `STM` monad forbids `IO`), so only reversible memory updates can sit inside a transaction. High write contention on one hot `TVar` also degrades STM via repeated abort storms.

### Event loops, futures and `async`/`await`

When a server handles 100,000 concurrent HTTP connections that spend 99% of their time waiting on sockets or databases, spawning 100,000 OS threads wastes gigabytes on stacks and thrashes the kernel scheduler.

An **event loop** (`epoll`/`kqueue`/`io_uring`) multiplexes all non-blocking sockets on one (or a few) OS threads. Early JS/Node code chained callbacks ("callback hell") or `Promise.then(...)`. **`async`/`await`** (C# 2012, Python, JS, Rust, Swift, Kotlin) lets you write sequential-looking code that **desugars at compile time into a state machine**:

```pseudo
// What you write:
async fun fetchGreeting(userId):
    user = await db.getUser(userId)      // suspension point 0
    msg  = await translate(user.locale)  // suspension point 1
    return msg + ", " + user.name

// What the compiler roughly generates (zero blocking OS thread!):
enum FetchState {
    Start(userId),
    WaitingUser(futureUser),
    WaitingMsg(user, futureMsg),
    Done
}
// Each call to poll(state, waker) advances until either Done or Pending!
```

Every local variable that lives *across* an `await` (like `user` above!) is promoted into a field of the state-machine struct (heap-allocated in JS/C#/Python; stored inline in a zero-allocation `Future` enum in Rust!). When the socket becomes readable, the event loop wakes the state machine to resume at the next `match` arm.

Note one famous design trade-off (**"What Color Is Your Function?"**, Bob Nystrom): `async` functions can `await` both async and sync functions, yet sync functions cannot cleanly `await` an `async` function—so `async` propagates upward through call stacks. (Languages with stackful coroutines / green threads like Go, Java virtual threads, and Erlang avoid coloring at the cost of a small runtime stack per task.)

> [!pause] Pause and check
> In the compiled `async` state machine for `fetchGreeting`, why must `user` be stored as a field inside `WaitingMsg` rather than staying on the CPU call stack?

<details class="answer">
<summary>Answer</summary>

When `translate(user.locale)` returns `Pending`, `poll()` returns control back to the event loop and its call-stack frame is destroyed. Storing `user` inside the state-machine object preserves it across the suspension until `translate` completes and `poll()` resumes.
</details>
