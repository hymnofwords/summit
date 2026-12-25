---
id: NET-04.02
title: "Distance-vector routing and RIP"
level: L2
hard: false
prereqs: ["NET-04.01"]
cues: ["distance vector", "RIP", "Bellman-Ford", "count to infinity", "split horizon", "poison reverse", "hold-down timer"]
---

In a **distance-vector** protocol, no router knows the full map of the network. Instead, each router maintains a table listing its best-known distance (cost) and next hop to every destination, and periodically whispers that table solely to its **direct neighbors** (*"routing by rumor"*).

### The distributed Bellman-Ford equation

Let $D_x(y)$ be router $x$'s estimated minimum cost to reach destination $y$, and let $c(x, v)$ be the cost of the direct link from $x$ to neighbor $v$. Each router repeatedly evaluates:

$$D_x(y) = \min_{v \in N(x)} \bigl\{ c(x, v) + D_v(y) \bigr\}$$

Whenever $x$ receives a neighbor $v$'s vector $D_v$, it updates its estimates. If any estimate changes, $x$ notifies its own neighbors. Once no estimates change, the network has converged to shortest paths — provably identical to centralized Bellman-Ford ([[GR-06]]).

### Worked convergence trace

Consider a 3-router chain `A —(1)— B —(1)— C` initially knowing only their direct links (distance `∞` to non-neighbors):

| Round | Router `A` vector `(to A, B, C)` | Router `B` vector | Router `C` vector |
|---|---|---|---|
| Init | `(0, 1, ∞)` | `(1, 0, 1)` | `(∞, 1, 0)` |
| 1 | Receives `B`: `(0, 1, 2)` via `B` | `(1, 0, 1)` | Receives `B`: `(2, 1, 0)` via `B` |
| 2 | No change (converged) | No change | No change |

Good news (new links or shorter costs) propagates rapidly at 1 hop per update round.

### Bad news travels slowly: count-to-infinity

Now suppose the link **`B — C` fails** (cost becomes `∞`). What happens if `A` and `B` run naive distance vector?

1. `B` detects `B — C` is down, but just before hearing anything else, `B` sees `A`'s old advertisement `D_A(C) = 2` (which secretly went *through `B`*!).
2. `B` updates `D_B(C) = 1 + 2 = 3` via `A`, and sends that to `A`.
3. `A` knows its route to `C` goes via `B`, so `A` updates `D_A(C) = 1 + 3 = 4` via `B`.
4. `B` sees `4`, updates to `5`, `A` updates to `6`, `7`, `8`, … looping packets back and forth between `A` and `B` until reaching **infinity**!

```python
def simulate_count_to_infinity(infinity=16):
    # Initially A->C = 2 (via B), B->C = 1 (direct), link B-C just broke!
    dA, dB = 2, 1
    history = []
    for step in range(infinity):
        # Naive updates: B hears A's stale route; then A hears B
        dB = min(infinity, 1 + dA)
        dA = min(infinity, 1 + dB)
        history.append((step + 1, dB, dA))
        if dA == infinity and dB == infinity:
            break
    return history

print(simulate_count_to_infinity(16)[:6])
# [(1, 3, 4), (2, 5, 6), (3, 7, 8), (4, 9, 10), (5, 11, 12), (6, 13, 14)]
```

### Mitigations and RIPv2

**RIP (Routing Information Protocol, RFC 2453)** runs over UDP port `520`, broadcasts/multicasts updates every **30 seconds**, uses **hop count** as its metric, and defines **infinity = 16** so count-to-infinity terminates (at the cost of restricting networks to at most 15 hops!).

Three standard defenses speed up bad-news handling:
- **Split horizon:** Never advertise a route back out the exact interface from which you learned it (`A` won't tell `B` about `C`).
- **Poison reverse:** Advertise routes learned from `B` back to `B` with metric **16 (unreachable)**, explicitly breaking 2-node loops.
- **Triggered updates + hold-down timers:** Send updates immediately on topology change instead of waiting 30 s, and ignore worse rumors about a recently failed destination during a hold-down window.

> [!watch] Split horizon does NOT solve 3-node loops
> In a triangle `A — B — C` with `C — D`, if `C — D` breaks, `A` and `B` can still bounce stale routes to `D` around the 3-node cycle (`A → B → C → A`) despite poison reverse on each single edge. That structural flaw is why large enterprises replaced RIP with link-state protocols (**OSPF / IS-IS**) or loop-free distance-vector variants (**EIGRP**).

<details class="answer">
<summary>Check: In RIPv2, why is the maximum valid path metric 15 hops instead of, say, 1000?</summary>

Because RIP handles bad-news loops by counting up to infinity (`16`). If infinity were 1000, a broken link would bounce packets through count-to-infinity for far longer (minutes or hours) before reaching unreachable. Choosing `16` bounds convergence time at the expense of network diameter.
</details>
