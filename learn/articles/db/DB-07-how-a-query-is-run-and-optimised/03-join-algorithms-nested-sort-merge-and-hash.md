---
id: DB-07.03
title: "Join algorithms: nested, sort-merge and hash"
level: L4
hard: true
prereqs: ["DB-07.02"]
cues: ["nested loop join", "block nested loop", "index nested loop", "hash join", "Grace hash join", "sort-merge join", "build side", "probe side", "spill to disk", "hash batch"]
---

Joining two tables $R$ ($M$ pages, $|R|$ rows) and $S$ ($N$ pages, $|S|$ rows) is usually the single most expensive step in a SQL query. Every relational engine implements three core join algorithms, each dominating in a different regime.

### 1. Nested-Loop Join (NLJ)

- **Naive / Simple NLJ:** for every tuple $r \in R$, scan *all* of $S$. Cost: $M + |R| \cdot N$ page reads. Catastrophic for large tables!
- **Block Nested-Loop (BNL):** load a chunk of $B - 2$ pages of outer $R$ into RAM, scan $S$ once per chunk. Cost drops by a factor of $B - 2$: $M + \lceil M / (B - 2) \rceil \cdot N$. Works for **any** join predicate (even `<`, `LIKE`, arbitrary expressions).
- **Index Nested-Loop (INL):** for every row $r \in R$, look up matching rows in $S$ using an **index on $S$'s join key**. Cost: $M + |R| \cdot C_{\text{index}}$.
  - *Blazingly fast* when $|R|$ is small (e.g., 50 filtered orders joining 10 million customers).
  - *Disaster* when $|R|$ is accidentally huge (e.g., 500,000 rows causing 500,000 random B+tree probes!).

### 2. Sort-Merge Join (SMJ)

Works for **equijoins** (`R.a = S.b`):
1. Sort both $R$ and $S$ on their join key (skip sorting if an input already arrives ordered from a clustered/B+tree index!).
2. Walk two pointers forward in lockstep, emitting matches (handling duplicate key groups with a tiny mark/rewind).

```pseudo
i = 0; j = 0
while i < len(R) and j < len(S):
    if R[i].key < S[j].key: i++
    elif R[i].key > S[j].key: j++
    else:
        emit all pairs matching key R[i].key
        advance i, j past that key group
```

**Best when:** inputs are already pre-sorted, output needs `ORDER BY` on the join key, or inputs are gigantic and skewed (Sort-Merge degrades gracefully without hash-collision blowups!).

### 3. Hash Join (and Grace Hash Join)

The **workhorse** for large unsorted equijoins (`=`):

1. **Build phase:** pick the **smaller** relation (say $R$) and build an in-memory hash table keyed by its join attribute.
2. **Probe phase:** stream every tuple of the **larger** relation $S$, hash its join key, and probe the hash table in $O(1)$!

```text
Smaller table R ---> [ Hash Table in RAM (key -> rows) ]
                                  ^
Larger table S  ---> hash(s.key) -+  emit matching (r, s)
```

- **When $R$ fits in RAM:** total I/O is simply **$M + N$**—each table is read *once*!
- **When $R$ exceeds RAM (Grace Hash Join / multi-batch):** hash both $R$ and $S$ with a partition function $h_1$ into $k$ disk-backed bucket pairs $(R_i, S_i)$ so each $R_i$ fits in RAM, then run an in-memory hash join (using a second hash function $h_2$) on each pair $(R_i, S_i)$! Cost is $3(M + N)$ (partition write + read back).

> [!why] Why Hash Join beats Nested-Loop on big joins
> Suppose $|R| = 100{,}000$ and $|S| = 1{,}000{,}000$ (unsorted, no index). Simple Nested-Loop does $10^{11}$ comparisons. Hash Join does roughly $1.1 \times 10^6$ hash operations—**nearly 100,000× fewer operations**!

| algorithm | non-equijoin (`<`, `!=`)? | needs index? | extra RAM | memory-spill behaviour |
|---|---|---|---|---|
| Index Nested-Loop | limited (range on B+tree) | **yes** | tiny | none |
| Block Nested-Loop | **yes** | no | small buffer | degrades smoothly |
| Sort-Merge | no (equijoin) | optional | sort buffer | predictable $O(N \log N)$ |
| Hash Join | no (equijoin) | no | holds smaller side | Grace multi-batch ($3(M+N)$) |

> [!pause] Pause and check
> Why must a Hash Join always choose the **smaller** table (after `WHERE` filtering!) as the **build** side rather than the larger table?
> <details class="answer">
> <summary>Reveal answer</summary>
> Only the **build** side must reside in the in-memory hash table (the probe side simply streams through one row at a time!). Picking the smaller side minimizes RAM usage and prevents spilling into slower multi-batch disk partitions (Grace Hash Join).
> </details>
