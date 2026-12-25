---
id: PL-07.03
title: "The actor model and supervision trees"
level: L3
hard: false
prereqs: ["PL-07.01"]
cues: ["actor model", "mailbox", "location transparency", "Erlang", "OTP", "supervision tree", "let it crash", "backpressure", "Akka", "Elixir", "shared-nothing"]
---

> [!story] Independent post-office clerks
> Imagine a company where every employee sits in a soundproof office with a single locked desk (private state) and a mail slot on the door (the **mailbox**). Nobody can reach into another employee's desk. To collaborate, you drop a letter into someone's slot and walk away. If one clerk trips over a bug and drops unconscious, nobody else's desk gets corrupted—their manager simply hires a fresh replacement with a clean desk and keeps the company running.

Carl Hewitt introduced the **Actor model** in 1973; Joe Armstrong and colleagues made it legendary in **Erlang/OTP** (powering telecom switches targeting 99.9999999% uptime—~32 ms downtime per year).

### The three laws of an actor

An **actor** is the primitive unit of computation: it owns **strictly private state**, an **address**, and an asynchronous FIFO **mailbox**. Upon dequeuing *one* message at a time (single-threaded inside the actor—zero internal locks needed!), an actor may do exactly three things:
1. **Send** finite asynchronous messages to addresses it knows (including itself).
2. **Create** a finite number of child actors.
3. **Update** its own local state / behaviour for the *next* message it processes.

Because actors share zero memory and communicate only via immutable messages, an actor's address works identically whether the target lives on the same CPU core or on a server across the ocean (**location transparency**)—making distributed failover and clustering natural extensions of the exact same model.

### CSP vs Actors

| Dimension | CSP (Go channels) | Actor model (Erlang/Elixir/Akka) |
|---|---|---|
| Identity | Processes anonymous; **channels** are named | **Actors** have addresses/PIDs |
| Coupling | Sender & receiver rendezvous through shared channel | Fire-and-forget async send to recipient mailbox |
| Buffering | Unbuffered (sync) or explicitly bounded | Conceptually unbounded mailbox (must guard in prod!) |
| Fault isolation | Shared process crash if panic unrecovered | Isolated actor heaps + supervisor restarts |

### Fault tolerance: "let it crash" and supervision trees

Defensive programming wraps every line in nested `try/catch` blocks trying to limp onward in a half-corrupted state. Erlang/OTP flips this philosophy: **let it crash**.

Each actor belongs to a hierarchical **supervision tree**. When a worker encounters an unexpected error, it dies immediately (its tiny private heap is reclaimed in one shot without stop-the-world global GC pauses!) and sends an exit signal to its **supervisor**, which applies a declared restart policy:

| Strategy | Meaning when child `B` crashes |
|---|---|
| `one_for_one` | Restart only `B` (independent sibling workers) |
| `one_for_all` | Restart `A`, `B`, `C` together (tightly coupled siblings) |
| `rest_for_one` | Restart `B` and every sibling started *after* `B` (startup dependency chain) |

To prevent infinite crash loops, supervisors enforce a **restart intensity budget** (e.g. max 3 restarts in 5 seconds); exceeding it escalates the crash one level *up* the tree.

> [!watch] Watch out: unbounded mailboxes and missing backpressure
> Fire-and-forget asynchronous sending creates a classic production hazard: if producers send 10,000 messages/sec while a single actor processes 1,000/sec, its mailbox silently swells to gigabytes until the node crashes with OOM! Production systems add **backpressure**—bounded mailboxes, demand-driven pulling (GenStage / Reactive Streams), explicit ack/credit protocols, or load shedding (dropping stale requests).

> [!pause] Pause and check
> Why does an actor never need a mutex to protect its own internal fields, even when 500 other actors send it messages simultaneously?

<details class="answer">
<summary>Answer</summary>

An actor processes messages from its mailbox **strictly sequentially, one message at a time**, and shares no mutable references to its internal state with any other actor. Only the runtime's internal mailbox enqueue needs thread safety.
</details>
