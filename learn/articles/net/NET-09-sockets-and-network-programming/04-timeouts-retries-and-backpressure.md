---
id: NET-09.04
title: "Timeouts, retries, backpressure and Nagle's algorithm"
level: L2
hard: false
prereqs: ["NET-09.01", "NET-05.04"]
cues: ["timeouts", "exponential backoff", "full jitter", "idempotency key", "retry storm", "backpressure", "circuit breaker", "Nagle", "delayed ACK", "TCP_NODELAY"]
---

Networks fail softly — hanging silently far more often than returning clean errors. Production network code defends against cascading outages with four essentials.

### 1. Explicit timeouts everywhere

Always bound **three distinct phases** (plus overall deadline):
- **Connect timeout:** Short (e.g., 1–3 s) — dead hosts should fail fast.
- **Read/write idle timeout:** Prevents stalled peers from pinning sockets forever.
- **End-to-end deadline:** Propagated across RPC hops (e.g., gRPC deadlines) so backends stop wasting work on requests the user already cancelled!

### 2. Exponential backoff with full jitter

If 1,000 clients retry every 1 s in lockstep after a blip, they smash the recovering server like a self-inflicted DDoS (**thundering herd / retry storm**). Combine exponential growth with **random jitter** (AWS Architecture Blog recommendation):

```python
import random

def full_jitter_delay(attempt: int, base: float = 0.1, cap: float = 10.0) -> float:
    temp = min(cap, base * (2 ** attempt))
    return random.uniform(0.0, temp)
```

Pair retries with:
- **Idempotency keys** (client-generated UUID stored with the mutation) so retried `POST /charge` executes at most once.
- **Retry budgets** (e.g., cap retries at 10% of active traffic) and **circuit breakers** (stop calling a clearly dead dependency briefly instead of piling up timeouts).

### 3. Backpressure via bounded queues

Unbounded in-memory queues turn transient slowness into catastrophic out-of-memory crashes. Bound every buffer and channel: when full, either **stop reading** (letting TCP's `rwnd` drop to 0 so the kernel pushes back automatically!), **shed load** (`503 Service Unavailable` / `429`), or drop oldest items for real-time telemetry.

### 4. The Nagle + Delayed ACK 40 ms stall

Two individually clever TCP optimizations collide catastrophically on chatty RPC protocols:
- **Nagle's algorithm (RFC 896):** Buffers small outbound writes until either a full `MSS` accumulates *or* all prior sent bytes are ACKed.
- **Delayed ACK (RFC 1122):** Waits up to **40 ms** (Linux) or **200 ms** (Windows) hoping to piggyback an ACK onto reply data.

Trace a write-write-read pattern (`send(header); send(body); recv(reply)`):
1. `header` leaves immediately; peer holds its ACK for 40 ms.
2. `body` is smaller than MSS and unACKed data is in flight → **Nagle holds `body`!**
3. Deadlock breaks only when the peer's **40 ms delayed-ACK timer fires**, cutting throughput to 25 RPCs/s!

**Fix:** Either merge header+body into a single buffer / `writev()`, or disable Nagle with **`TCP_NODELAY`** (standard for HTTP/2, Redis, databases, and games).

<details class="answer">
<summary>Check: Why is "full jitter" better than plain exponential backoff without randomness during a cluster outage?</summary>

Without randomness, clients that failed at the exact same moment all wake up together at `1 s`, `2 s`, `4 s`, creating sharp synchronized traffic spikes. Randomizing inside `[0, cap]` spreads retry load smoothly across time so the recovering service can drain cleanly.
</details>
