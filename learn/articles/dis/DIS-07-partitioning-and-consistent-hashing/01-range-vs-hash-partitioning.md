---
id: DIS-07.01
title: "Range partitioning, hash partitioning and the mod-N problem"
level: L1
hard: false
prereqs: ["HSH-01 (forward)", "DB-01"]
cues: ["range partitioning", "hash partitioning", "sharding", "hot spot", "key salting", "modulo N rebalancing", "secondary index"]
---

Partitioning (often called **sharding**) divides a large key-value table or database into disjoint subsets so both storage *and* read/write traffic scale horizontally across $N$ machines.

![Consistent hashing ring with virtual nodes for servers A, B, and C showing clockwise key ownership](img/overview.svg)

### Range partitioning

Assign each shard a contiguous sorted interval of keys (like volumes of an encyclopedia: `A–C`, `D–H`, `I–P`, `Q–Z`). Boundaries adjust dynamically as data grows (**range splits** and **merges** — used in Bigtable, HBase, Spanner, CockroachDB, MongoDB).

- **Huge advantage:** **Fast range scans!** Querying `events WHERE user_id = 'alice' AND ts BETWEEN t1 AND t2` hits **one single shard** sequentially on disk.
- **Fatal pitfall:** **Write hot spots!** If your primary key starts with a monotonically increasing **timestamp** or auto-increment ID, *100% of new writes land on the single rightmost shard* while every other node sits idle!
- **Fix (key salting):** Prepend a short hash prefix or random bucket byte (`hash(sensor_id) % 16 + ":" + timestamp`), scattering writes across 16 shards while requiring reads to fan out to just those 16 prefixes.

### Hash partitioning and why `hash(k) % N` fails

Hash each key uniformly onto an integer and assign shard `hash(k) % N` (using a fast non-cryptographic hash like xxHash, MurmurHash3, or SipHash — *never* Python's randomized per-process `hash()` across machines!).

- **Advantage:** Completely eliminates sequential hot spots — writes spread evenly across all $N$ shards.
- **Disadvantage 1:** Destroys sort order — **range queries must scan every shard**! (Hybrid trick: **compound key `(hash(tenant_id), timestamp)`** keeps one tenant's timestamps sorted together inside one shard!)
- **Disadvantage 2 (The `mod N` disaster):** Suppose $N = 4$ servers hold 1,000,000 cached items, and you add 1 server ($N = 5$). Almost every key changes bucket (`hash(k) % 4 != hash(k) % 5`)!

```python
def mod_n_churn(keys: int, n_old: int, n_new: int) -> float:
    moved = sum(1 for k in range(keys) if (k % n_old) != (k % n_new))
    return moved / keys

print(f"4 -> 5 nodes:  {mod_n_churn(100_000, 4, 5)*100:.1f}% moved")   # 80.0%!
print(f"9 -> 10 nodes: {mod_n_churn(100_000, 9, 10)*100:.1f}% moved")  # 90.0%!
print(f"99 -> 100:     {mod_n_churn(100_000, 99, 100)*100:.1f}% moved")# 99.0%!
```

Going from `99 → 100` servers instantly **evicts 99% of your cache** (triggering a database stampede!) or forces moving 99% of petabytes across the network. **Consistent hashing** solves this completely.

<details class="answer">
<summary>Check: If you shard an IoT metrics table by `timestamp` using range partitioning, what happens during normal ingestion?</summary>

Because all live sensors report roughly the *current* timestamp, every single write lands on the **one active rightmost shard** while older shards receive zero writes (**write hot spot**). Prefixing with a hash/device-bucket spreads writes evenly across all shards.
</details>
