---
id: DIS-07.02
title: "Consistent hashing rings and virtual nodes"
level: L2
hard: false
prereqs: ["DIS-07.01"]
cues: ["consistent hashing", "hash ring", "virtual nodes", "vnodes", "bisect", "K/N movement", "replication preference list", "load variance"]
---

Introduced by Karger et al. (1997) for Akamai CDNs and popularized by Amazon Dynamo, **consistent hashing** decouples key ownership from the literal server count $N$.

### The hash ring

Imagine the output space of a hash function (e.g., `[0, 2^32 - 1]`) bent into a **circle (ring)** wrapping `2^32 - 1` back to `0`:
1. Hash each server's name (`h("nodeA")`, `h("nodeB")`, `h("nodeC")`) to place nodes around the ring.
2. Hash any key `k` (`h(k)`) onto the same ring.
3. **Owner rule:** Walk **clockwise** from `h(k)` to the **first node encountered** (wrapping around past `0` if needed).

**Replication bonus:** To store $R = 3$ replicas of key `k`, simply keep walking clockwise and pick the first **3 *distinct physical* nodes** (**preference list**)!

### Why only $K / N$ keys move

When a new node `D` joins the ring, it lands inside *one* existing arc belonging to say `nodeB`. It claims **only the keys sitting directly between `nodeD`'s predecessor and `nodeD`** — **zero keys move between `A`, `C`, or anywhere else!** On average, adding or removing 1 node among $N$ remaps only **$K / N$ keys** (the theoretical minimum!).

### Virtual nodes (vnodes): fixing uneven arcs

With only 1 point per server on the ring, random placement creates huge skew — one unlucky server can easily own **3×–5×** more keys than another! Worse, if a node crashes, *all* of its load dumps onto **one single clockwise neighbor**, risking a cascading crash!

**Virtual nodes (vnodes)** fix both problems: place **$V$ points per physical server** (`"nodeA#0"`, `"nodeA#1"`, ..., `"nodeA#149"`) around the ring!
- Standard deviation of load drops by **$\sim 1/\sqrt{V}$** (at $V = 150$, imbalance typically falls below 5–10%!).
- If `nodeA` dies, its 150 small slices scatter evenly across **all surviving servers** instead of crushing one neighbor!
- Heterogeneous hardware is trivial: give a `2×`-RAM server `2V` vnodes!

### Clean Python implementation (`bisect`)

```python
import bisect, hashlib

class ConsistentHashRing:
    def __init__(self, nodes=(), vnodes=128):
        self.vnodes = vnodes
        self.positions: list[int] = []
        self.owners: dict[int, str] = {}
        for n in nodes:
            self.add_node(n)

    @staticmethod
    def _hash(label: str) -> int:
        return int.from_bytes(hashlib.blake2b(label.encode(), digest_size=8).digest(), "big")

    def add_node(self, node: str) -> None:
        for v in range(self.vnodes):
            h = self._hash(f"{node}#{v}")
            if h not in self.owners:
                self.owners[h] = node
                bisect.insort(self.positions, h)

    def remove_node(self, node: str) -> None:
        for v in range(self.vnodes):
            h = self._hash(f"{node}#{v}")
            if self.owners.pop(h, None) is not None:
                idx = bisect.bisect_left(self.positions, h)
                del self.positions[idx]

    def get_node(self, key: str) -> str:
        if not self.positions:
            raise ValueError("Empty ring")
        h = self._hash(key)
        idx = bisect.bisect_right(self.positions, h)
        if idx == len(self.positions):
            idx = 0  # wrap around ring
        return self.owners[self.positions[idx]]
```

Lookup takes **$O(\log(N \cdot V))$** binary search — nanoseconds in C/Rust/Go and microseconds in Python.

<details class="answer">
<summary>Check: On a consistent-hash ring holding 3 replicas of each key, if `nodeA#1` and `nodeA#2` happen to sit adjacent clockwise after `h(k)`, should `k` be replicated to both?</summary>

**No!** Walking the ring to build a replica preference list must **skip duplicate physical nodes** (storing replicas on `R` *distinct physical servers*, ideally in distinct failure domains/racks!).
</details>
