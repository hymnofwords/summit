---
id: DS-22.02
title: "Counting Bloom filters and Cuckoo filters"
level: L4
hard: false
prereqs: ["DS-22.01", "DS-20.03"]
cues: ["counting Bloom filter", "CBF", "counter overflow", "cuckoo filter", "fingerprint", "partial-key cuckoo hashing", "deletable filter", "XOR alternate bucket"]
---

> [!story] Tally marks instead of switches, and initials in cubbies
> Standard Bloom filters are write-only: once you flip a light switch ON, you forget whether 1 guest or 5 guests flipped it, so you can never safely turn it OFF. Two designs add deletion cleanly: **Counting Bloom filters** replace each switch with a tiny tally counter (easy, $4\times$ bigger), while **Cuckoo filters** store tiny **name initials (fingerprints)** inside a bucketised cuckoo table—smaller than Bloom at low error rates *and* deletable!

### 1. Counting Bloom Filter (CBF)

Replace each 1-bit slot in a Bloom filter with a small **$c$-bit counter** (almost always **$c = 4$ bits**, storing values `0..15`):
- **`add(x)`:** increment `count[h_i(x)]` for $i = 1 \dots k$.
- **`delete(x)`:** decrement `count[h_i(x)]` for $i = 1 \dots k$. *(Only safe for keys genuinely present!)*
- **`mightContain(x)`:** return `true` iff all $k$ counters are $> 0$.

**Why 4 bits?** With optimal $k = \frac{m}{n}\ln 2$, the expected count per bucket is $\ln 2 \approx 0.693$. By Poisson tail bounds, the probability *any* single counter reaches $\ge 16$ is bounded by $\binom{kn}{16}\frac{1}{m^{16}} \le \frac{(\ln 2)^{16}}{16!} \approx \mathbf{1.37 \times 10^{-16}}$! Even if an adversary or extreme skew pushes a counter to `15`, **saturating** it at `15` (never wrapping to `0` and never decrementing a saturated counter!) prevents false negatives.

**Cost:** **$4\times$ the memory** of a standard Bloom filter (e.g. ~38 bits/item for $\varepsilon = 1\%$).

### 2. Cuckoo Filter (Fan, Andersen, Kaminsky & Mitzenmacher, 2014)

A **Cuckoo filter** adapts bucketised cuckoo hashing ([[DS-20.03]]) by storing only a tiny **$f$-bit fingerprint** `fp = fingerprint(x)` (never the full key!) inside buckets of **$b = 4$ slots**.

Wait: if we do not store the full key `x`, how do we compute an evicted fingerprint's **alternate bucket** `i2`?! By the clever **partial-key cuckoo hashing** XOR trick:

$$i_1 = \mathrm{hash}(x) \qquad\qquad i_2 = i_1 \oplus \mathrm{hash}(\mathrm{fp})$$

Check the **involution property**: XORing `i2` with `hash(fp)` returns **`i1` right back** ($i_2 \oplus \mathrm{hash}(\mathrm{fp}) = i_1$)! So you can bounce fingerprints back and forth between their two candidate buckets *without ever seeing the original key `x` again!*

- **`lookup(x)`:** compute `fp`, `i1`, `i2`; return `true` iff `fp` sits inside bucket `i1` or bucket `i2` (**just 2 cache-line reads**, vs $k = 7$–$10$ random memory reads in a Bloom filter!).
- **`delete(x)`:** remove **one** matching copy of `fp` from bucket `i1` or `i2`.
- **False-positive rate:** querying an absent item compares `fp` against up to $2b = 8$ stored fingerprints, so:
  $$\varepsilon \approx 1 - \left(1 - \frac{1}{2^f}\right)^{2b} \approx \frac{2b}{2^f}$$
- **Space per item** (load factor $\alpha \approx 0.95$ with $b = 4$):
  $$\text{bits/item} = \frac{f}{\alpha} \approx \frac{\log_2(1/\varepsilon) + \log_2(2b)}{0.95} = \frac{\log_2(1/\varepsilon) + 3}{0.95}$$

### Bloom vs Counting Bloom vs Cuckoo filter

| Property | Bloom | Counting Bloom | **Cuckoo filter** |
|---|---|---|---|
| Supports deletion? | No | Yes | **Yes** (if key was added!) |
| Lookup cache misses | Up to $k$ (7–10) | Up to $k$ | **At most 2** |
| Bits/item at $\varepsilon = 1\%$ | `9.6` | `38.4` | `10.2` (close!) |
| Bits/item at $\varepsilon = 0.01\%$ | `19.2` | `76.8` | **`17.2` (beats Bloom!)** |
| Fixed max capacity? | Degrades smoothly | Degrades smoothly | Hard cap (insert fails if full) |

*(Crossover point: Cuckoo filters use **less memory than even standard non-deletable Bloom filters** whenever target $\varepsilon < \sim 3\%$! Note one caveat: if the exact same key is inserted more than $2b = 8$ times, all slots fill and insertion fails.)*

> [!pause] Pause and check
> Why does a Cuckoo filter require the **XOR formula** `i2 = i1 ^ hash(fp)` instead of using two independent full-key hashes `h1(x)` and `h2(x)`?

<details class="answer">
<summary>Answer</summary>

The filter discards the full key `x` and stores only its short fingerprint `fp`. During an eviction kick, it needs to know the victim's alternate bucket using *only* its current bucket index and `fp`. Because XOR is its own inverse, `cur ^ hash(fp)` maps `i1 → i2` and `i2 → i1` seamlessly.
</details>
