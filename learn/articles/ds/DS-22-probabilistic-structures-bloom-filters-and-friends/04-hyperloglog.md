---
id: DS-22.04
title: "HyperLogLog and distinct counting"
level: L4
hard: true
prereqs: ["PRB-01", "DS-20.01"]
cues: ["HyperLogLog", "HLL", "LogLog", "cardinality estimation", "distinct count", "harmonic mean", "leading zeros", "linear counting", "sparse representation", "standard error 1.04"]
---

> [!story] Guessing how many coins someone flipped from their longest streak of heads
> If a friend walks in and says "my longest streak of tails before the first head was **2**," they probably tossed a coin only a handful of times. If they say "my longest streak was **20** tails in a row," they almost certainly tossed it around **$2^{20} \approx 1{,}000{,}000$** times! One single max streak is noisy—so split the coin tosses into 16,384 independent buckets, track each bucket's record streak, and take their **harmonic mean** to crush outliers.

Counting **distinct elements** (`COUNT(DISTINCT user_id)`) exactly requires $\Omega(n)$ memory (a hash set of every seen ID). **HyperLogLog** (Flajolet, Fusy, Gandouet & Meunier, 2007) estimates cardinalities past $10^9$ within **~0.8–2% error** using only **a few kilobytes**—powering Redis `PFADD`/`PFCOUNT`, BigQuery, PostgreSQL extensions, ClickHouse, and Spark!

### The algorithm: split hash + leading zeros + harmonic mean

Choose precision parameter $p \in [4, 16]$ (giving **$m = 2^p$ registers** `M[0 .. m-1]`, all initialised to `0`).

**On `add(x)`:**
1. Compute a uniform 64-bit hash `h = hash(x)`.
2. Use the **top $p$ bits** as the bucket/register index: `j = h >> (64 - p)`.
3. Inspect the **remaining $64 - p$ bits** `w`, and compute **`ρ(w)` = position of the leftmost `1`-bit (1-indexed)** (i.e. `leading_zeros(w) + 1`).
4. Update register: `M[j] = max(M[j], ρ(w))`. *(Duplicates produce the exact same `(j, ρ)` → idempotent!)*

**Intuition:** each bucket receives roughly $n/m$ distinct items. The probability of seeing $\rho(w) \ge k$ is $2^{-(k-1)}$, so the max observed $\rho$ tracks $\log_2(n/m)$. Notice why **HyperLogLog** crushed earlier **LogLog** (which used the *geometric/arithmetic mean*): a single lucky bucket hitting $\rho = 25$ blows up an ordinary mean, whereas the **harmonic mean** dampens huge outliers naturally!

**On `count()`:** compute the bias-corrected harmonic mean estimator:

$$Z = \left(\sum_{j=0}^{m-1} 2^{-M[j]}\right)^{-1} \qquad\qquad \hat{n} = \alpha_m \, m^2 \, Z$$

where the bias-correction constant $\alpha_m$ is:
- $\alpha_{16} = 0.673$, $\alpha_{32} = 0.697$, $\alpha_{64} = 0.709$, and for $m \ge 128$:
  $$\alpha_m = \frac{0.7213}{1 + 1.079 / m}$$

### Exact accuracy & register width

Flajolet et al. proved the **relative standard error (SE)** is asymptotically:

$$\mathrm{SE} \approx \frac{1.04}{\sqrt{m}}$$

*(For 95% confidence, double it: $\pm 2\cdot\mathrm{SE}$; for 99.7%, triple it.)*

| Precision $p$ | Registers $m = 2^p$ | Memory (6 bits/reg) | Standard error ($1.04/\sqrt{m}$) |
|---|---|---|---|
| `10` | `1,024` | `768 B` | `3.25%` |
| `12` | `4,096` | `3 KB` | `1.63%` |
| **`14`** (Redis!) | **`16,384`** | **`12 KB`** | **`0.81%`** |
| `16` | `65,536` | `48 KB` | `0.41%` |

*How many bits per register?* With 64-bit hashes, `ρ(w)` is at most $64 - p + 1 \le 60$, which fits comfortably in **6 bits** (`0..63`)! (Even 5 bits covers up to $2^{32} \approx 4$ billion per bucket in original 32-bit HLL.)

### Range corrections, sparse mode and distributed merging

1. **Small-range correction (Linear Counting):** when $\hat{n} \le 2.5 m$ and $V > 0$ registers are still **`0`**, switch to the more accurate **Linear Counting** formula:
   $$\hat{n} = m \ln\!\left(\frac{m}{V}\right)$$
   *(Google's **HyperLogLog++** improves medium-range transitions further with empirical bias-subtraction tables!)*
2. **Large-range correction** (only needed for 32-bit hashes near $2^{32}$): when $\hat{n} > \frac{1}{30} 2^{32}$, use $-2^{32}\ln(1 - \hat{n}/2^{32})$ to correct hash-space saturation. *(64-bit hashes eliminate this completely up to astronomical counts!)*
3. **Sparse representation:** when a filter holds only 5 elements, allocating 12 KB is wasteful—store a compact sorted list of `(bucket, ρ)` pairs and convert to dense registers only when it grows past the dense size.
4. **Exact lossless merging:** to combine HLLs from 1,000 distributed servers (with the same $p$ and hash), simply take **`M[j] = max(M_1[j], M_2[j], ..., M_k[j])`** — commutative, associative, idempotent (**a join-semilattice / CRDT**)! The merged estimate equals what you would get from feeding every unique item into one single HLL!

> [!pause] Pause and check
> Why can you merge two HyperLogLogs with element-wise `max` without *double-counting* users who appeared in both shards?

<details class="answer">
<summary>Answer</summary>

Every user hashes deterministically to the same `(bucket j, leading-zero rank ρ)`. Taking `max(M_1[j], M_2[j])` produces the exact same register values as if the union of all items had been hashed into one HLL in any order—duplicates are completely idempotent.
</details>
