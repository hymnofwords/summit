---
id: DIS-05.03
title: "Multi-leader replication and CRDTs"
level: L3
hard: true
prereqs: ["DIS-04.03", "DIS-05.01"]
cues: ["multi-leader", "write conflict", "LWW", "Last-Write-Wins", "CRDT", "CvRDT", "CmRDT", "join-semilattice", "G-Counter", "PN-Counter", "OR-Set"]
---

With **multi-leader replication** (one writable leader per geographic region, or each offline mobile device acting as its own local leader), writes succeed locally in milliseconds even while transoceanic cables are severed. The price is **write conflicts**: two leaders concurrently modify the exact same key before hearing about each other.

### Why Last-Write-Wins (LWW) is dangerous

The laziest conflict strategy attaches a wall-clock timestamp to each write and keeps whichever has the highest number. **LWW silently discards concurrent writes** — and worse, under 50 ms of NTP skew, a *causally newer* write can lose to an *older* one! Use LWW only when keys are immutable/append-only or occasional data loss is acceptable (e.g., ephemeral caches or heartbeats).

### CRDTs: Conflict-Free Replicated Data Types

**CRDTs** (Shapiro et al., 2011) are specialized data structures guaranteed to **converge mathematically to the exact same state on every replica** — with **zero central coordination**, regardless of message reordering, duplication, or temporary partitions!

There are two equivalent flavors:
- **State-based (CvRDT):** Replicas periodically send their *entire* state (or deltas) and merge via a **join function $\sqcup$** forming a **join-semilattice** — meaning $\sqcup$ must satisfy three algebraic laws:
  1. **Commutative:** $a \sqcup b = b \sqcup a$ (arrival order doesn't matter).
  2. **Associative:** $(a \sqcup b) \sqcup c = a \sqcup (b \sqcup c)$ (grouping doesn't matter).
  3. **Idempotent:** $a \sqcup a = a$ (duplicate deliveries don't matter!).
- **Operation-based (CmRDT):** Replicas broadcast individual *operations* (requires reliable, duplicate-free causal delivery; smaller network payloads).

### Three essential state-based CRDTs

1. **G-Counter (Grow-only Counter):** One array `P[0..N-1]` — replica `i` only ever increments `P[i]`. Merge takes **element-wise `max`** (`max(a[k], b[k])`). Total value = `sum(P)`.
2. **PN-Counter (Increment & Decrement Counter):** Pair of two G-Counters `(P, N)` — increments touch `P[i]`, decrements touch `N[i]`. Merge takes element-wise `max` on both. Value = `sum(P) - sum(N)`.
3. **OR-Set (Observed-Remove Set):** Supports *both* `add` and `remove` cleanly! Each `add(x)` attaches a **globally unique tag** `(x, unique_id)`. `remove(x)` deletes only the tags currently *observed* on that replica. If Replica A concurrently calls `add(milk)` (new tag `t2`) while Replica B calls `remove(milk)` (removing old tag `t1`), merging keeps `(milk, t2)` (**add-wins semantics** — never losing a concurrent add!).

```python
class PNCounter:
    def __init__(self, replica_id: str):
        self.id = replica_id
        self.p: dict[str, int] = {}
        self.n: dict[str, int] = {}

    def inc(self, delta: int = 1):
        self.p[self.id] = self.p.get(self.id, 0) + delta

    def dec(self, delta: int = 1):
        self.n[self.id] = self.n.get(self.id, 0) + delta

    def value(self) -> int:
        return sum(self.p.values()) - sum(self.n.values())

    def merge(self, other: "PNCounter") -> None:
        for k, v in other.p.items():
            self.p[k] = max(self.p.get(k, 0), v)
        for k, v in other.n.items():
            self.n[k] = max(self.n.get(k, 0), v)

a, b = PNCounter("A"), PNCounter("B")
a.inc(5); b.inc(3); b.dec(1)
a.merge(b); b.merge(a)
assert a.value() == b.value() == 7  # exact convergence regardless of order/dupes!
```

> [!watch] What CRDTs CANNOT enforce
> CRDTs merge local state without consulting anyone else — so they **cannot enforce global invariants** like *"account balance never drops below \$0"* or *"unique username registration."* Enforcing those requires consensus/coordination ([[DIS-06]]).

<details class="answer">
<summary>Check: Why does a naive single-integer counter fail as a state-based CRDT if merged via `max(a, b)`?</summary>

Suppose both replicas start at `0`. Replica A increments to `1`, and Replica B *concurrently* increments to `1`. Merging with `max(1, 1)` returns **`1` instead of `2`** — losing one increment! A **G-Counter** tracks one slot per replica so concurrent increments sum cleanly to `2`.
</details>
