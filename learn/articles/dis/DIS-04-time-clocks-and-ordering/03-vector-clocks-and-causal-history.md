---
id: DIS-04.03
title: "Vector clocks, causal history and version vectors"
level: L2
hard: true
prereqs: ["DIS-04.02"]
cues: ["vector clock", "version vector", "Dotted Version Vector", "causal history", "conflict detection", "siblings", "Charron-Bost"]
---

Scalar Lamport clocks lose concurrent relationships (`L(a) < L(b)` cannot distinguish *causal* from *concurrent*). **Vector clocks** (Fidge 1988, Mattern 1989) capture the **exact** happens-before partial order.

### Vector clock rules

For a system of $N$ nodes, every node $i$ maintains an integer vector `V_i[0..N-1]` initialized to all zeros:
1. **Local event or send on node $i$:** Increment own entry `V_i[i] += 1`. Attach a copy of `V_i` to any outgoing message.
2. **Receive `(m, W)` on node $i$:** Take the element-wise maximum `V_i[k] = max(V_i[k], W[k])` for all $k$, then increment `V_i[i] += 1`.

### Exact comparison theorem (IFF!)

Define partial order $\le$ element-wise:
- $U \le W \iff \forall k,\; U[k] \le W[k]$.
- $U < W \iff U \le W \text{ and } U \ne W$.
- $U \parallel W$ (**concurrent**) $\iff \neg(U \le W) \text{ and } \neg(W \le U)$.

**Theorem:** $a \to b \iff V(a) < V(b)$, and **$a \parallel b \iff V(a) \parallel V(b)$**!

```python
def vc_compare(u: list[int], w: list[int]) -> str:
    u_le = all(a <= b for a, b in zip(u, w))
    w_le = all(b <= a for a, b in zip(u, w))
    if u == w:
        return "equal"
    if u_le:
        return "before"      # u -> w
    if w_le:
        return "after"       # w -> u
    return "concurrent"      # u || w (CONFLICT!)

print(vc_compare([2, 1, 0], [3, 1, 2]))  # before
print(vc_compare([2, 1, 0], [1, 2, 0]))  # concurrent
```

### Worked 3-node trace (`[A, B, C]`)

| Step | Event | `V_A` | `V_B` | `V_C` |
|---|---|---|---|---|
| 0 | Init | `[0,0,0]` | `[0,0,0]` | `[0,0,0]` |
| 1 | `a1` (A sends `m1` to B) | **`[1,0,0]`** | `[0,0,0]` | `[0,0,0]` |
| 2 | `c1` (C local event) | `[1,0,0]` | `[0,0,0]` | **`[0,0,1]`** |
| 3 | `b1` (B recv `m1`) | `[1,0,0]` | **`[1,1,0]`** | `[0,0,1]` |
| 4 | `b2` (B sends `m2` to C) | `[1,0,0]` | **`[1,2,0]`** | `[0,0,1]` |
| 5 | `c2` (C recv `m2`) | `[1,0,0]` | `[1,2,0]` | **`[1,2,2]`** |

Check pairs:
- `a1 [1,0,0]` vs `c2 [1,2,2]` → **`before`** ($a_1 \to c_2$).
- `b1 [1,1,0]` vs `c1 [0,0,1]` → **`concurrent`** (index 0: `1>0`, index 2: `0<1`!).

### Version vectors and practical limits

Leaderless databases (Dynamo, Riak, Voldemort) use **version vectors** (tracking *replica writes* per key rather than arbitrary internal events) to detect **concurrent conflicting writes ("siblings")** — letting the app merge two shopping carts via union instead of silently clobbering one with wall-clock LWW!

> [!hard] Space lower bound (Charron-Bost, 1991)
> Capturing exact causality across $N$ nodes mathematically **requires vectors of size $\Omega(N)$** — no clever compression can beat $N$ in the worst case. That is why huge client populations never put *client IDs* inside version vectors; they use **server/replica IDs** (bounded, e.g., 3–5 replicas) or **Dotted Version Vectors (DVV)**.

<details class="answer">
<summary>Check: Compare vector timestamps `[1, 4, 2]` and `[2, 3, 2]`. Did one cause the other?</summary>

**No — they are concurrent (`[1,4,2] || [2,3,2]`).** Index 0 has `1 < 2`, while index 1 has `4 > 3`. Neither vector dominates the other, indicating a potential write conflict!
</details>
