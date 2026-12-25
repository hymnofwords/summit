---
id: DS-22.01
title: "Bloom filters and exact error bounds"
level: L4
hard: false
prereqs: ["DS-20.01", "PRB-01"]
cues: ["Bloom filter", "false positive rate", "zero false negatives", "optimal k", "bits per item", "Kirsch-Mitzenmacher", "double hashing"]
---

> [!story] Punch-card stamps on a concert pass
> Imagine checking whether a visitor is on a 10-million-name guest list using only a strip of lights. Each time a guest registers, you compute 7 deterministic light positions from their name and switch those 7 bulbs ON. Later, to check a visitor: if *even one* of their 7 bulbs is OFF, they are **definitely NOT** on the list! If all 7 are ON, they are *probably* on the list—unless other guests happened to light those same 7 bulbs by coincidence.

Burton Howard Bloom (1970) invented the **Bloom filter**: an array of **$m$ bits** (all initially `0`) paired with **$k$ independent hash functions** $h_1, \dots, h_k : U \to \{0, \dots, m-1\}$.

- **`add(x)`:** set bits `bits[h_i(x)] = 1` for all $i = 1 \dots k$.
- **`mightContain(x)`:** return `true` iff `bits[h_i(x)] == 1` for all $i = 1 \dots k$.
- **One-sided error:** **zero false negatives** (if `x` was inserted, its $k$ bits are permanently `1`), **small false-positive probability $\varepsilon$**.
- **No deletion:** clearing a bit could accidentally break another item sharing that bit, creating false negatives! (See [[DS-22.02]].)

![Bloom filter with m=12 bits and k=3 hash functions showing inserts and a false-positive lookup](img/overview.svg)

### Exact false-positive probability derivation

Insert $n$ distinct items into an $m$-bit array using $k$ independent uniform hashes ($kn$ total bit-sets):
1. Probability a specific bit is *still `0`* after 1 hash: $1 - \frac{1}{m}$.
2. Probability it is *still `0`* after all $kn$ hashes:
   $$\left(1 - \frac{1}{m}\right)^{kn} \approx e^{-kn/m}$$
3. Probability a specific bit is `1`: $1 - e^{-kn/m}$.
4. Probability all $k$ probed bits of an *absent* query are `1` (false positive):
   $$p \approx \left(1 - e^{-kn/m}\right)^k$$

### Optimal number of hashes $k$ and bits per item $m/n$

Holding $m/n$ fixed, calculus minimises $p$ when **exactly 50% of the bits are set** ($e^{-kn/m} = \frac{1}{2}$), yielding:

$$k_{\mathrm{opt}} = \frac{m}{n}\ln 2 \approx 0.693\,\frac{m}{n}$$

Plug $k_{\mathrm{opt}}$ back in to get $\varepsilon \approx \left(\frac{1}{2}\right)^{k} = (0.6185)^{m/n}$. Solving for the required **bits per item**:

$$\frac{m}{n} = -\frac{\ln \varepsilon}{(\ln 2)^2} \approx \mathbf{1.44 \log_2\!\left(\frac{1}{\varepsilon}\right)}$$

| Target false-positive rate $\varepsilon$ | Bits per item $m/n$ | Optimal hashes $k$ | Size for 10M items |
|---|---|---|---|
| `10%` (`0.1`) | `4.8` bits | `3` | `5.7 MB` |
| `1%` (`0.01`) | **`9.6` bits** | **`7`** | **`11.4 MB`** |
| `0.1%` (`0.001`) | `14.4` bits | `10` | `17.2 MB` |
| `0.01%` (`0.0001`) | `19.2` bits | `13` | `22.9 MB` |

*(Information-theoretic lower bound for any static filter with FP rate $\varepsilon$ is $\log_2(1/\varepsilon)$ bits/item—so a Bloom filter is within a constant factor $1.44\times$ of optimal!)*

### Two practical tricks

1. **Kirsch–Mitzenmacher double hashing (2006):** you do **not** need $k$ separate expensive hash computations! Compute just **two** independent hashes $h_1(x), h_2(x)$ and simulate all $k$ probes via:
   $$g_i(x) = \bigl(h_1(x) + i \cdot h_2(x)\bigr) \bmod m \qquad (i = 0, \dots, k-1)$$
   with **no asymptotic loss** in false-positive rate!
2. **Union / merge:** for two Bloom filters with identical $(m, k, \text{hashes})$, their union is simply **bitwise `OR`** (and approximate intersection size can be estimated from `AND` popcounts!).

*(Remember **overfilling** kills a Bloom filter: if you insert $2n$ items into a filter sized for $n$, bit density climbs past 50% and $\varepsilon$ skyrockets!)*

> [!pause] Pause and check
> Suppose a Bloom filter sized for $\varepsilon = 1\%$ ($m/n = 9.6$, $k = 7$) is accidentally filled with **twice as many** items ($n' = 2n$). Roughly what fraction of bits are `1`, and what happens to the false-positive rate?

<details class="answer">
<summary>Answer</summary>

The fraction of `0` bits becomes $e^{-7 \cdot 2 / 9.6} \approx e^{-1.46} \approx 0.232$, so **76.8%** of bits are `1`. The false-positive rate jumps from $1\%$ to $0.768^7 \approx \mathbf{15.7\%}$—over $15\times$ worse than designed!
</details>
