## The 60-second version

Without shared memory or a universal clock, two nodes cannot rely on wall-clock timestamps to decide **"which write happened first?"**

- **Physical clocks & NTP:** Quartz crystals drift tens of ppm (seconds per day). **NTP** synchronizes UTC time over UDP `123`, computing offset $\theta$ and delay $\delta$, yet cannot prevent **time jumping backward** or asymmetric error. Use **monotonic clocks** for elapsed durations; **TrueTime** (Google Spanner) returns an explicit uncertainty interval $[t - \epsilon, t + \epsilon]$ and waits out $\epsilon$ (**commit wait**) ([[DIS-04.01]]).
- **Happens-before & Lamport clocks:** Lamport's causal relation $a \to b$ defines a **partial order**. Scalar **Lamport timestamps** guarantee $a \to b \implies L(a) < L(b)$, **but NOT the converse** (cannot detect concurrent events!). Tie-breaking by `(L(a), node_id)` gives a total order arbitrary on concurrent events ([[DIS-04.02]]).
- **Vector clocks:** An array of $N$ counters tracks causal history across $N$ nodes with an **exact iff guarantee**: $a \to b \iff V(a) < V(b)$, letting systems precisely detect **concurrent conflicting writes (siblings)**. Charron-Bost proved size $\Omega(N)$ is unavoidable in general ([[DIS-04.03]]).
- **Consistent cuts & Chandy–Lamport:** A **consistent snapshot** never records receiving a message without also recording sending it. **Chandy–Lamport** captures both node states *and* in-flight messages on FIFO channels using marker tokens without pausing execution ([[DIS-04.04]]).

## Use this when

**Measuring RPC latency or implementing timeouts.** **NEVER** subtract `time.time()` (time-of-day wall clock); always use `time.monotonic()` / `CLOCK_MONOTONIC` ([[DIS-04.01]]).

**Stamping database writes with Last-Write-Wins (LWW) timestamps.** Clock skew of just 50 ms silently drops newer writes! Replace with Lamport/Hybrid Logical Clocks or version vectors + conflict detection ([[DIS-04.02]], [[DIS-04.03]]).

**Building distributed shopping carts or CRDT/leaderless stores that detect conflicts.** Track causality with **version vectors** / Dotted Version Vectors ([[DIS-04.03]]).

**Snapshotting streaming pipelines or distributed actors without stopping traffic.** Use **Chandy–Lamport** marker barriers (the backbone of Apache Flink!) ([[DIS-04.04]], [[DIS-08.05]]).

### A reply dated before the question

One machine logs a question at 10:04. A second logs its reply at 10:03. Before assuming the logs were reversed, think about the clocks.

The second clock might run several minutes behind. A message still gives you a reliable ordering clue. Its send happened before its receipt, and receipt came before the reply. Draw arrows for these dependencies. Events on separate machines with no chain of arrows between them may have no causal order you need to preserve.

## When you're stuck on a problem like this

Pick the right notion of time for the job.

| Question | Right clock tool |
|---|---|
| How long did this function take? | **Monotonic clock** (never jumps backward) |
| What calendar date does this log display? | **Time-of-day UTC clock** (NTP-synced) |
| Which event *could* have caused another? | **Vector clock** / Version vector |
| Need a unique deterministic global tie-break order? | **Lamport clock** + `(node_id)` |
| Need global real-time external consistency? | **TrueTime** (GPS+atomic) or single Raft leader |

### Three small cases

**An automated benchmark prints `-0.42 seconds` latency.** NTP stepped the wall clock backward mid-request. Switch to `monotonic_ns()` / `perf_counter_ns()`.

**A replicated key-value store loses an update even though both clients saw success.** Both used client wall-clock LWW; Client B's clock ran 200 ms behind Client A, so B's *later* write lost the timestamp comparison silently.

**A naive cluster snapshot shows a bank balance totaling \$1,100 instead of \$1,000.** Node B was snapshotted *after* receiving a \$100 transfer that Node A was snapshotted *before* sending — violating causal consistency! **Chandy–Lamport** fixes this by capturing in-flight channel messages.

## Cheat card

- **NTP formulas** (timestamps $t_1$ send, $t_2$ srv recv, $t_3$ srv send, $t_4$ client recv):
  - Round-trip delay: $\delta = (t_4 - t_1) - (t_3 - t_2)$
  - Estimated offset: $\theta = \frac{(t_2 - t_1) + (t_3 - t_4)}{2}$ (uncertainty bounded by $\pm \delta/2$)
- **Lamport clock rules:** Local/send: `c += 1`. Recv `(m, ts)`: `c = max(c, ts) + 1`.
  - Guarantee: $a \to b \implies L(a) < L(b)$ (one-way!).
- **Vector clock rules:** Local/send: `V[i] += 1`. Recv `(m, W)`: `V[k] = max(V[k], W[k])` for all `k`, then `V[i] += 1`.
  - Guarantee: $a \to b \iff V(a) < V(b)$ (**exact iff!**).
  - Concurrent: $V(a) \parallel V(b)$ when neither dominates element-wise.
- **Consistent cut:** $e \in C \text{ and } e' \to e \implies e' \in C$.
- **Chandy–Lamport requirement:** **FIFO** point-to-point channels.
