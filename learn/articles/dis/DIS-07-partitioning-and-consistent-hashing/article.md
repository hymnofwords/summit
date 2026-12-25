## The 60-second version

When data outgrows one server's disk, RAM, or write throughput, **partitioning (sharding)** splits keys across $N$ nodes so every machine stores only $1/N$ of the dataset.

- **Range vs hash partitioning:** **Range sharding** sorts keys into contiguous intervals (great for range scans, vulnerable to **timestamp/sequential hot spots**). **Hash sharding** scatters writes uniformly, yet naive `hash(k) % N` remaps **almost every key** when $N$ changes! ([[DIS-07.01]]).
- **Consistent hashing & vnodes:** Place both keys and nodes onto a circular ring $[0, 2^{32})$; each key walks clockwise to its first node. Adding/removing one node moves only **$O(K/N)$ keys**! Adding **$V$ virtual nodes (vnodes)** per physical server shrinks load variance from wildly skewed to $\sim 1/\sqrt{V}$ ([[DIS-07.02]]).
- **Zero-ring alternatives:** **Rendezvous hashing (HRW)** picks $\arg\max_i h(k, \text{node}_i)$ with zero ring state and trivial weighted nodes. **Jump Consistent Hash** uses **zero memory** and $O(\ln N)$ time (only for contiguous integer buckets `0..N-1`!). **Maglev** builds a flat $O(1)$ lookup table for edge load balancers ([[DIS-07.03]]).
- **Routing, indexes & hot keys:** Route requests via a **coordinator**, **gossip ring**, or **smart client**. Secondary indexes trade write amplification (**global**) against **scatter-gather tail latency** (**local**). Defend single-celebrity **hot keys** with local caching, key salting, or read replicas ([[DIS-07.04]]).

## Use this when

**Adding a cache server to Redis/Memcached wipes out 90% of cache hits.** You used `hash(k) % N` instead of **consistent hashing** or rendezvous hashing ([[DIS-07.01]], [[DIS-07.02]]).

**One database shard pegs 100% CPU while the other 15 sit idle.** Either a **sequential range key** (like `created_at` timestamps) or a single viral **hot key** (celebrity profile, flash sale item) — add key salting or local cache + coalescing ([[DIS-07.01]], [[DIS-07.04]]).

**Building a software L4 load balancer or sharded proxy.** Pick **Maglev** (fast $O(1)$ lookup) or **Rendezvous hashing** (arbitrary node additions/removals + weights) ([[DIS-07.03]]).

**Not this topic:** keeping *copies* of each shard consistent across failures is replication ([[DIS-05]]) and consensus ([[DIS-06]]).

### Adding a machine to the ring

Place servers at positions 10, 40 and 80 on a circle numbered 0 to 99. Assign each key to the first server clockwise from its position. Who owns keys at 22, 36 and 75?

The first two go to 40 and the last goes to 80. Now add a server at 30. Only 22 moves among these examples. Drawing the short arc from 10 to 30 shows exactly which keys change owners and why the rest can stay where they are.

## When you're stuck on a problem like this

Match your partitioning bug to its structural cause.

1. **Unbalanced shard sizes:** Too few **vnodes** on a consistent-hash ring! Increase from 1 to **100–200 vnodes per node** ([[DIS-07.02]]).
2. **Every query hits every shard:** Missing shard key in `WHERE`, or querying a **local secondary index** (**scatter-gather**) ([[DIS-07.04]]).
3. **Resharding storm during rolling deploy:** Wait briefly or use graceful draining — don't immediately shift ring positions on a 2-second GC hiccup! ([[DIS-07.02]], [[DIS-07.04]]).
4. **Can't use Jump Consistent Hash with named servers?** Jump hash only supports removing the *last* bucket `N - 1` — use **Rendezvous** or a **ring** when arbitrary middle nodes fail ([[DIS-07.03]]).

### Algorithm comparison

| Method | Lookup time | Memory | Keys moved on $+1$ node | Arbitrary node removal? |
|---|---|---|---|---|
| `hash(k) % N` | $O(1)$ | $O(1)$ | **$\approx 100\%$** (`N/(N+1)`) | No |
| **Consistent hash ring** ($V$ vnodes) | $O(\log(NV))$ | $O(NV)$ | **$\approx K/N$** | Yes |
| **Rendezvous (HRW)** | $O(N)$ | $O(N)$ | **$\approx K/N$** (exact min!) | Yes |
| **Jump Consistent Hash** | $O(\ln N)$ | **$O(1)$** | **$\approx K/(N+1)$** (exact min!) | **No** (tail only) |
| **Maglev** | **$O(1)$** | $O(M)$ table | Near-minimal | Yes |

## Cheat card

- **Key movement (`hash(k) % N`):** Changing $N \to N + 1$ moves fraction $\frac{N}{N + 1}$ of all keys (e.g., 90% going from 9 → 10!).
- **Consistent hash ring:** Store sorted `(hash(node#v), node)` array; lookup via binary search (`bisect_right`), wrapping modulo array length.
- **Vnode rule of thumb:** `100–256` vnodes per uniform node (weight heterogeneous hardware proportionally!).
- **Hot-key salting:** Append random suffix `0..S-1` on writes (`user123#7`); reads fan out across `S` salted keys (or use caching for pure read hot keys).
- **Local vs global secondary index:** Local = fast writes, slow scatter-gather reads; Global = fast single-shard reads, cross-shard async/2PC writes.
