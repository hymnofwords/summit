## The 60-second version

A hash table gives expected $O(1)$ insert, lookup, and delete by mapping keys into array indices—yet real-world performance depends heavily on **hash quality**, **collision layout**, **deletion handling**, and **CPU cache lines**.

- **Hash functions** need **avalanche** (flipping 1 input bit flips ~50% of output bits). Non-cryptographic hashes (`splitmix64`, `xxHash`, `wyhash`) are blazing fast; untrusted keys require keyed PRF hashes (**SipHash**) or **universal hashing** to stop **HashDoS** $O(n^2)$ collision attacks ([[DS-20.01]]).
- **Separate chaining** stores linked lists per bucket (handles $\alpha > 1$ gracefully, poor cache locality). **Open addressing** stores keys flat in the array using linear, quadratic, or double-hashing probes—requiring **tombstones** (or backward shifting) on delete ([[DS-20.02]]).
- **Modern open addressing:** **Robin Hood hashing** steals slots from "rich" keys to slash probe-length variance (and deletes cleanly via **backward shift**); **SwissTable** checks **16 control bytes at once via SIMD**; **cuckoo hashing** guarantees **$O(1)$ worst-case lookup** (at most 2 probes!) below ~50% load ([[DS-20.03]]).
- **Resizing & static sets:** amortized doubling spikes latency on one insert (fixed by **incremental resizing** in Redis), and **FKS two-level perfect hashing** gives $O(1)$ worst-case lookup in $O(n)$ space for fixed key sets ([[DS-20.04]]).

## Use this when

**A competitive-programming `unordered_map` hits TLE on crafted integer inputs.** Default C++ identity hash + power-of-two modulus collides catastrophically; mix keys with `splitmix64` and a random seed ([[DS-20.01]]).

**An open-addressed table slows down after thousands of inserts and deletes despite low item count.** Accumulated **tombstones** fill empty slots and extend unsuccessful probes; track tombstone count and rehash ([[DS-20.02]]).

**You need predictable $O(1)$ worst-case reads or extreme cache speed.** Consider cuckoo hashing (2 probes max), SwissTable (SIMD 16-slot probes), or FKS perfect hashing (static keys) ([[DS-20.03]], [[DS-20.04]]).

**A latency-sensitive service freezes every time a multi-million-key map grows.** Use incremental two-table rehashing (Redis `dict`) ([[DS-20.04]]).

**Not this topic:** basic array/map counting usage is in [[DS-01]]; polynomial rolling string hashes for substring matching are in [[HSH-01]]; probabilistic Bloom/cuckoo *filters* are in [[DS-22]].

## When you're stuck on a problem like this

1. **Always check the load factor $\alpha = n / m$.** Linear probing collapses near $\alpha \ge 0.8$; resize at $\alpha \approx 0.5$–$0.7$ (or $0.875$ for SwissTable) ([[DS-20.02]], [[DS-20.03]]).
2. **Never use power-of-two masking `h & (m-1)` on raw unmixed hashes.** Only the bottom bits get used! Mix high bits down or use a prime modulus ([[DS-20.01]], [[DS-20.04]]).
3. **Never write `EMPTY` when deleting from open addressing.** That breaks probe chains for later keys; use a tombstone or Robin Hood backward shift ([[DS-20.02]], [[DS-20.03]]).
4. **Watch out for adversarial keys on public APIs.** Always seed hashes per process with a secret key (SipHash) ([[DS-20.01]]).

### Three small cases

**`std::unordered_map<int, int>` times out on $2 \cdot 10^5$ multiples of a bucket prime.** Anti-hash hack inputs force $O(n)$ chains; adding a random XOR + `splitmix64` restores instant $O(1)$ ([[DS-20.01]]).

**A linear-probing table at $\alpha = 0.9$ takes ~50 probes on a miss.** Expected unsuccessful probes are $\frac{1}{2}(1 + \frac{1}{(1-\alpha)^2}) = 50.5$ ([[DS-20.02]]).

**A read-only compiler keyword table needs guaranteed 1-lookup speed with zero collisions.** Build an FKS two-level perfect hash table (or `gperf` minimal perfect hash) ([[DS-20.04]]).

## Cheat card

| Strategy | Miss probes (expected) | Hit probes (expected) | Worst-case lookup | Max practical $\alpha$ |
|---|---|---|---|---|
| Separate chaining | $1 + \alpha$ (or $\approx \alpha$ wait) | $1 + \frac{\alpha}{2}$ | $O(n)$ | $\sim 0.75$–$1.0$ |
| Linear probing | $\frac{1}{2}\left(1 + \frac{1}{(1-\alpha)^2}\right)$ | $\frac{1}{2}\left(1 + \frac{1}{1-\alpha}\right)$ | $O(n)$ | $\sim 0.5$–$0.7$ |
| Double hashing (uniform) | $\frac{1}{1-\alpha}$ | $\frac{1}{\alpha}\ln\frac{1}{1-\alpha}$ | $O(n)$ | $\sim 0.7$–$0.85$ |
| Robin Hood (linear) | Same mean, tiny variance! | Low variance | $O(\log n)$ w.h.p. | $\sim 0.8$–$0.9$ |
| SwissTable (SIMD) | $\approx$ uniform (16-way H2 filter) | ~1 cache miss | $O(n)$ | $0.875$ ($7/8$) |
| Cuckoo (2 tables) | $\le 2$ probes | $\le 2$ probes | **$O(1)$** | $\sim 0.48$ |

**The one sentence.** Fast hash tables are built on two pillars: a well-mixed (adversary-resistant) hash function and a flat, cache-friendly probing layout that keeps load factor and probe variance tightly bounded.
