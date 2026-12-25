---
id: DS-20.01
title: "Hash functions, avalanche and universal hashing"
level: L2
hard: false
prereqs: ["DS-01"]
cues: ["hash function", "avalanche effect", "splitmix64", "FNV-1a", "SipHash", "HashDoS", "universal hashing", "load factor", "bit mixing"]
---

> [!story] Shuffling cards cleanly before dealing
> If a casino dealer only cuts the deck once, players holding sequential cards sit side by side. If a hash function maps sequential integers `1, 2, 3` or strings `"user_1", "user_2"` to nearby slots, collisions pile up into long traffic jams. A good hash function scrambles *every* input bit across *every* output bit so nearby keys scatter independently across the entire table.

A hash table stores $n$ keys across $m$ buckets. The **load factor** is:

$$\alpha = \frac{n}{m}$$

To achieve expected $O(1)$ operations, the hash function $h : U \to \{0, \dots, m - 1\}$ must scatter keys uniformly across all $m$ buckets—even when the input keys follow ugly patterns (multiples of 8, sequential IDs, aligned pointers, or strings sharing a prefix).

![Hash table collision comparison between separate chaining linked buckets and linear probing primary clusters](img/overview.svg)

### The avalanche effect and bit mixing

A strong non-cryptographic hash obeys the **strict avalanche criterion**: flipping *any single bit* of the input flips each output bit with probability $\approx 50\%$.

Classic fast hashes used inside hash tables:
- **`splitmix64`** (great for 64-bit integer keys, popular in competitive programming to defeat `unordered_map` hacks):
  ```pseudo
  fun splitmix64(x):
      x = (x + 0x9e3779b97f4a7c15) mod 2^64
      x = ((x ^ (x >> 30)) * 0xbf58476d1ce4e5b9) mod 2^64
      x = ((x ^ (x >> 27)) * 0x94d049bb133111eb) mod 2^64
      return x ^ (x >> 31)
  ```
- **FNV-1a** (simple byte-by-byte XOR-then-multiply): tiny and fast for short strings, weak avalanche on crafted suffixes.
- **`xxHash` / `wyhash` / `FxHash`:** modern high-throughput non-cryptographic hashes used inside compilers and databases (Rust `rustc` uses `FxHash` internally on trusted keys; note `FxHash` is *not* DoS-safe!).

### Universal hashing (mathematical guarantee)

No single *deterministic* hash function can be collision-free against all inputs: if $|U| > m$, an adversary can always find a giant set of keys that all hash to bucket `0`!

Carter and Wegman (1979) solved this by picking $h$ **randomly at runtime** from a **universal family $\mathcal{H}$**: a family where, for *any* two distinct keys $x \ne y$,

$$\Pr_{h \in \mathcal{H}}[h(x) = h(y)] \le \frac{1}{m}$$

The classic integer universal family picks a prime $p > \max(U)$, random $a \in \{1, \dots, p-1\}$, and random $b \in \{0, \dots, p-1\}$:

$$h_{a,b}(x) = \bigl((a x + b) \bmod p\bigr) \bmod m$$

Even for a **worst-case adversarial** sequence of $n$ keys, the expected number of collisions involving any key $x$ is at most $\sum_{y \ne x} \frac{1}{m} = \frac{n-1}{m} < \alpha$—giving provable expected $O(1)$ time!

### HashDoS and SipHash

In 2011, researchers demonstrated **HashDoS** attacks against web frameworks (PHP, Python, Ruby, Java, Node): sending a single small HTTP POST with ~60,000 crafted form-field keys that all collided in the server's deterministic hash table drove parsing from $O(n)$ to $O(n^2)$, pinning CPU at 100% for minutes!

Defense: **keyed pseudorandom functions** such as **SipHash-1-3 / SipHash-2-4** (default in Rust `std::collections::HashMap` and Python 3.4+). Each process generates a secret random 128-bit seed at startup; without knowing the seed, an attacker cannot predict which keys collide.

> [!pause] Pause and check
> Why is `hash(x) = x` (the identity hash used by libstdc++ `std::unordered_map<int, int>`) dangerous even on non-malicious inputs like memory pointers aligned to 8 bytes if the table size is a power of two?

<details class="answer">
<summary>Answer</summary>

Every 8-byte-aligned pointer ends in `000` in binary, so `x & (m - 1)` maps every key only into buckets `0, 8, 16, ...`—immediately leaving 7/8 of the table permanently empty and multiplying collisions by $8\times$!
</details>
